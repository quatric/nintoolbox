#include "lib-fspack.h"
#include <stddef.h>
#include <string.h>

#define FSP_BANK_SIZE 0x2000u

static u32 fsp_le32 (const u8 *p)
{
	return (u32)p[0] | (u32)p[1] << 8 | (u32)p[2] << 16 | (u32)p[3] << 24;
}

bool IsFsPack (const u8 *data, uint data_size, u64 file_size)
{
	if (!data || data_size < 4 || file_size < 4 + 16)
		return false;

	const u32 count = fsp_le32 (data);
	if (!count || count > 0x10000)
		return false;

	const u64 table_end = 4 + 16 * (u64)count;
	if (table_end > data_size || table_end > file_size)
		return false;

	u64 min_off = ~(u64)0;
	for (u32 i = 0; i < count; i++)
	{
		const u8 *rec = data + 4 + 16 * (size_t)i;
		const u32 off = fsp_le32 (rec + 4);
		const u32 size = fsp_le32 (rec + 8);
		const u32 nbanks = fsp_le32 (rec + 12);

		// the bank count is fixed by the decoded size
		if (!size || !nbanks || nbanks > 0x1000)
			return false;
		if (((u64)size + FSP_BANK_SIZE - 1) / FSP_BANK_SIZE != nbanks)
			return false;

		const u64 head_end = (u64)off + 4 * (u64)nbanks + 8;
		if (off < table_end || head_end > file_size)
			return false;
		if (off < min_off)
			min_off = off;

		// the first bank header is checked whenever it is inside the buffer
		if (head_end <= data_size)
		{
			const u8 *bank0 = data + off + 4 * (size_t)nbanks;
			const u32 mode = fsp_le32 (bank0);
			const u32 len = fsp_le32 (bank0 + 4);
			const u32 expect = size < FSP_BANK_SIZE ? size : FSP_BANK_SIZE;
			if ((mode != 0 && mode != 1) || len != expect)
				return false;
		}
	}
	// blocks start right after the table
	return min_off == table_end;
}

// Bit reader and LZ decoder for mode-1 banks. Bits are read MSB first from
// little-endian 32-bit words. Reads past the end of the stream return zero;
// the decoder gives up once that has happened too often.
typedef struct
{
	const u8 *in, *inend;
	u32 bb;		// bit buffer
	int bl;		// bits left in bb
	int overrun;
	u8 *out, *outbeg, *outend;
	bool err;
} fsp_state;

static u32 fsp_rd32 (fsp_state *s)
{
	u32 v = 0;
	for (int i = 0; i < 4; i++)
		if (s->in + i < s->inend)
			v |= (u32)s->in[i] << (8 * i);
	if (s->in >= s->inend && ++s->overrun > 8)
		s->err = true;
	s->in += 4;
	return v;
}

static int fsp_bit (fsp_state *s)
{
	if (!s->bl)
	{
		s->bb = fsp_rd32 (s);
		s->bl = 32;
	}
	const int c = (int)(s->bb >> 31);
	s->bb <<= 1;
	s->bl--;
	return c;
}

// Reads n (0..32) bits.
static u32 fsp_bits (fsp_state *s, u32 n)
{
	if (!n)
		return 0;
	if (!s->bl)
	{
		s->bb = fsp_rd32 (s);
		s->bl = 32;
	}
	const u32 fb = n < (u32)s->bl ? n : (u32)s->bl;
	u32 r = fb == 32 ? s->bb : s->bb >> (32 - fb);
	s->bb = fb == 32 ? 0 : s->bb << fb;
	s->bl -= (int)fb;
	n -= fb;
	if (!n)
		return r;

	s->bb = fsp_rd32 (s);
	s->bl = (int)(32 - n);
	r = (r << n) + (s->bb >> (32 - n));
	s->bb <<= n;
	return r;
}

static void fsp_put (fsp_state *s, u8 b)
{
	if (s->out >= s->outend)
		s->err = true;
	else
		*s->out++ = b;
}

// Copies len bytes from dist bytes back in the output.
static void fsp_copy (fsp_state *s, u32 len, u32 dist)
{
	if (!dist || dist > (size_t)(s->out - s->outbeg))
	{
		s->err = true;
		return;
	}
	while (len-- && !s->err)
		fsp_put (s, s->out[-(ptrdiff_t)dist]);
}

// Gamma-style value: bits interleaved with continuation flags.
static u32 fsp_gamma (fsp_state *s)
{
	u32 v = 1;
	do
		v = 2 * v + (u32)fsp_bit (s);
	while (fsp_bit (s));
	return v;
}

bool FsPackDecodeBank (const u8 *src, uint src_size, u8 *dst, uint dst_size)
{
	if (!src || !dst)
		return false;

	fsp_state s;
	memset (&s, 0, sizeof s);
	s.in = src;
	s.inend = src + src_size;
	s.out = s.outbeg = dst;
	s.outend = dst + dst_size;

	u32 lit_bits = 0;	// bits used by the plain literal path
	u32 lit_base = 0;	// value added to plain literals
	u32 off_bits = 8;	// low bits of long distances
	u32 last_dist = 1;

	for (;;)
	{
		if (s.err)
			return false;

		if (fsp_bit (&s))
		{
			// literal
			fsp_put (&s, (u8)(fsp_bits (&s, lit_bits) + lit_base));
			continue;
		}
		if (fsp_bit (&s))
		{
			// match with a gamma-coded length and distance
			u32 len = fsp_gamma (&s);
			if (len == 2)
			{
				// reuse the last distance
				fsp_copy (&s, fsp_gamma (&s), last_dist);
				continue;
			}
			len -= 3;
			const u32 hi = len;
			const u32 lo = fsp_bits (&s, off_bits);
			const u32 dist = lo + (hi << off_bits);
			len = fsp_gamma (&s);
			if (dist >= 0x10000)
				len += 3;
			else if (dist >= 0x37ff)
				len += 2;
			else if (dist >= 0x27f)
				len += 1;
			else if (dist <= 127)
				len += 4;
			last_dist = dist;
			fsp_copy (&s, len, dist);
			continue;
		}
		if (!fsp_bit (&s))
		{
			// short match, or the end-of-stream and parameter codes
			const u32 d = fsp_bits (&s, 7);
			if (d)
			{
				last_dist = d;
				fsp_copy (&s, fsp_bits (&s, 2) + 2, d);
				continue;
			}
			const u32 code = fsp_bits (&s, 2);
			if (!code)
				break;
			off_bits = fsp_bits (&s, code + 3);
			continue;
		}
		// four-bit distance: 0 is a literal zero, otherwise a short copy,
		// with a stored-run or a parameter change for the negative codes
		const int k = (int)fsp_bits (&s, 4) - 1;
		if (k == 0)
		{
			fsp_put (&s, 0);
			continue;
		}
		if (k > 0)
		{
			if ((size_t)k > (size_t)(s.out - s.outbeg))
				return false;
			fsp_put (&s, s.out[-k]);
			continue;
		}
		if (!fsp_bit (&s))
		{
			// literal width and base change
			lit_base = 0;
			const int c = fsp_bit (&s);
			lit_bits = 7 + (u32)c;
			if (!c)
				lit_base = fsp_bits (&s, 8);
			continue;
		}
		do
			for (int i = 0; i < 256; i++)
				fsp_put (&s, (u8)fsp_bits (&s, 8));
		while (fsp_bit (&s));
	}
	if (s.err)
		return false;
	return (uint)(s.out - s.outbeg) == dst_size;
}
