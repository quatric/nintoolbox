// SPDX-License-Identifier: GPL-2.0+
#include "lib-gen4text.h"
#include "lib-sbuf.h"
#include "gen4text-chars.inc"

static uint g4_le16 (const u8 *p) { return p[0] | p[1] << 8; }
static uint g4_le32 (const u8 *p) { return (uint)p[0] | (uint)p[1] << 8 | (uint)p[2] << 16 | (uint)p[3] << 24; }
static void g4_put16 (u8 *p, uint v) { p[0] = (u8)v, p[1] = (u8)(v >> 8); }
static void g4_put32 (u8 *p, uint v) { g4_put16 (p, v & 0xffff), g4_put16 (p + 2, v >> 16); }

#define G4_COUNT(a) (sizeof (a) / sizeof (*(a)))

static uint g4_code_to_cp (uint code)
{
	size_t lo = 0, hi = G4_COUNT (g4_by_code);
	while (lo < hi)
	{
		const size_t mid = (lo + hi) / 2;
		if (g4_by_code[mid].code == code)
			return g4_by_code[mid].cp;
		if (g4_by_code[mid].code < code)
			lo = mid + 1;
		else
			hi = mid;
	}
	return 0;
}

static int g4_cp_to_code (uint cp)
{
	size_t lo = 0, hi = G4_COUNT (g4_by_cp);
	while (lo < hi)
	{
		const size_t mid = (lo + hi) / 2;
		if (g4_by_cp[mid].cp == cp)
			return g4_by_cp[mid].code;
		if (g4_by_cp[mid].cp < cp)
			lo = mid + 1;
		else
			hi = mid;
	}
	return -1;
}

// the offset and the length (in characters) of entry i, taken from the encrypted table
static void g4_entry (const u8 *d, uint seed, uint i, size_t *off, uint *len)
{
	uint k = (((seed * 0x2fd) & 0xffff) * (i + 1)) & 0xffff;
	k |= k << 16;
	*off = g4_le32 (d + 4 + 8 * (size_t)i) ^ k;
	*len = g4_le32 (d + 8 + 8 * (size_t)i) ^ k;
}

// Checks the structure; returns the number of entries (0 = not a message bank).
static uint g4_scan (const u8 *d, size_t size)
{
	if (size < 12)
		return 0;
	const uint cnt = g4_le16 (d), seed = g4_le16 (d + 2);
	if (!cnt || 4 + 8 * (size_t)cnt > size)
		return 0;
	size_t pos = 4 + 8 * (size_t)cnt;
	for (uint i = 0; i < cnt; i++)
	{
		size_t off;
		uint len;
		g4_entry (d, seed, i, &off, &len);
		if (off != pos || !len || len > (size - pos) / 2)
			return 0;
		const uint key = ((0x91bd3 * (i + 1)) + 0x493d * (len - 1)) & 0xffff;
		if ((g4_le16 (d + off + 2 * (size_t)(len - 1)) ^ key) != 0xffff)
			return 0;
		pos += 2 * (size_t)len;
	}
	return pos == size ? cnt : 0;
}

bool IsGen4Text (const u8 *d, size_t size)
{
	return g4_scan (d, size) != 0;
}

// 0xF100, then 15 bit words that hold 9 bit characters (a final 0x1FF is padding), then 0xFFFF
static uint g4_unpack (const uint *w, uint n, uint *out)
{
	uint m = 0, bits = 0, acc = 0;
	for (uint k = 1; k + 1 < n; k++)
	{
		acc |= (w[k] & 0x7fff) << bits;
		bits += 15;
		while (bits >= 9)
		{
			const uint c = acc & 0x1ff;
			acc >>= 9;
			bits -= 9;
			if (c == 0x1ff)
				return m;
			out[m++] = c;
		}
	}
	return m;
}

// out needs m + 4 words
static uint g4_pack (const uint *c, uint m, uint *out)
{
	uint n = 0, bits = 0, acc = 0;
	out[n++] = 0xf100;
	for (uint k = 0; k < m; k++)
	{
		acc |= c[k] << bits;
		bits += 9;
		while (bits >= 15)
		{
			out[n++] = acc & 0x7fff;
			acc >>= 15;
			bits -= 15;
		}
	}
	if (bits)
		out[n++] = (acc | (0x7fffu << bits)) & 0x7fff;
	out[n++] = 0xffff;
	return n;
}

static void g4_put_cp (sbuf_t *b, uint cp)
{
	char u[4];
	uint n;
	if (cp < 0x80)
		u[0] = (char)cp, n = 1;
	else if (cp < 0x800)
		u[0] = (char)(0xc0 | cp >> 6), u[1] = (char)(0x80 | (cp & 63)), n = 2;
	else if (cp < 0x10000)
		u[0] = (char)(0xe0 | cp >> 12), u[1] = (char)(0x80 | ((cp >> 6) & 63)), u[2] = (char)(0x80 | (cp & 63)), n = 3;
	else
		u[0] = (char)(0xf0 | cp >> 18), u[1] = (char)(0x80 | ((cp >> 12) & 63)), u[2] = (char)(0x80 | ((cp >> 6) & 63)),
			u[3] = (char)(0x80 | (cp & 63)), n = 4;
	sb_write (b, u, n);
}

static void g4_render (sbuf_t *b, const uint *w, uint m)
{
	for (uint k = 0; k < m; k++)
	{
		const uint c = w[k];
		if (c == 0xfffe && k + 2 < m && w[k + 2] <= 16 && k + 3 + w[k + 2] <= m)
		{
			const uint argc = w[k + 2];
			sb_printf (b, "{@%04x", w[k + 1]);
			for (uint a = 0; a < argc; a++)
				sb_printf (b, a ? ",%04x" : ":%04x", w[k + 3 + a]);
			sb_puts (b, "}");
			k += 2 + argc;
		}
		else if (c == 0xe000)
			sb_puts (b, "\\n");
		else if (c == 0x25bc)
			sb_puts (b, "\\r");
		else if (c == 0x25bd)
			sb_puts (b, "\\f");
		else
		{
			const uint cp = g4_code_to_cp (c);
			if (cp)
				g4_put_cp (b, cp);
			else
				sb_printf (b, "\\u%04x", c);
		}
	}
}

enumError DecodeGen4Text (const u8 *d, size_t size, char **text, size_t *text_size)
{
	const uint cnt = g4_scan (d, size);
	if (!cnt)
		return ERR_INVALID_DATA;
	const uint seed = g4_le16 (d + 2);
	sbuf_t b = { 0 };
	sb_printf (&b, "#gen4text seed=%04x\n", seed);
	enumError err = ERR_OK;
	for (uint i = 0; i < cnt && !err; i++)
	{
		size_t off;
		uint len;
		g4_entry (d, seed, i, &off, &len);
		uint *w = MALLOC (((size_t)len * 2 + 4) * sizeof (uint));
		if (!w)
		{
			err = ERR_OUT_OF_MEMORY;
			break;
		}
		uint *c = w + len;
		uint key = (0x91bd3 * (i + 1)) & 0xffff;
		for (uint k = 0; k < len; k++)
		{
			w[k] = g4_le16 (d + off + 2 * (size_t)k) ^ key;
			key = (key + 0x493d) & 0xffff;
		}
		bool comp = false;
		uint m = len - 1;
		const uint *chars = w;
		if (len >= 2 && w[0] == 0xf100)
		{
			// only if the compression is the canonical one, so that the string can be written back as it is
			const uint cm = g4_unpack (w, len, c);
			uint *chk = MALLOC (((size_t)cm + 4) * sizeof (uint));
			if (chk)
			{
				const uint cn = g4_pack (c, cm, chk);
				comp = cn == len && !memcmp (chk, w, len * sizeof (uint));
				FREE (chk);
			}
			if (comp)
				chars = c, m = cm;
		}
		if (comp)
			sb_printf (&b, "%u:c\t", i);
		else
			sb_printf (&b, "%u\t", i);
		g4_render (&b, chars, m);
		sb_puts (&b, "\n");
		FREE (w);
	}
	if (err || b.fail)
	{
		FREE (b.d);
		return err ? err : ERR_OUT_OF_MEMORY;
	}
	*text = b.d;
	*text_size = b.n;
	return ERR_OK;
}

typedef struct g4_str_t
{
	uint *w; // the characters, later the words of the string including the terminator
	uint n;
	bool comp;
} g4_str_t;

static int g4_hex (const char *q, const char *end, uint *val, const char **next)
{
	uint v = 0, n = 0;
	while (q < end && n < 4 && isxdigit ((u8)*q))
	{
		const u8 c = (u8)*q++;
		v = v << 4 | (uint)(c <= '9' ? c - '0' : (c | 32) - 'a' + 10);
		n++;
	}
	*val = v;
	*next = q;
	return (int)n;
}

// one line of text -> characters; the number of the entry is only used for messages
static enumError g4_parse_text (const char *q, const char *le, g4_str_t *s, uint entry)
{
	uint cap = (uint)(le - q) + 4;
	s->w = MALLOC ((size_t)cap * sizeof (uint));
	s->n = 0;
	if (!s->w)
		return ERR_OUT_OF_MEMORY;
	while (q < le)
	{
		uint code[20], nc = 0;
		const u8 c = (u8)*q;
		if (c == '\\' && q + 1 < le && (q[1] == 'n' || q[1] == 'r' || q[1] == 'f'))
			code[nc++] = q[1] == 'n' ? 0xe000 : q[1] == 'r' ? 0x25bc : 0x25bd, q += 2;
		else if (c == '\\' && q + 6 <= le && q[1] == 'u' && g4_hex (q + 2, le, &code[0], &(const char *){ 0 }) == 4)
			nc = 1, q += 6;
		else if (c == '{' && q + 1 < le && q[1] == '@')
		{
			uint cmd, argc = 0, a;
			const char *p = q + 2;
			if (!g4_hex (p, le, &cmd, &p))
				return ERROR0 (ERR_INVALID_DATA, "Gen4 text: bad variable in entry %u\n", entry);
			code[nc++] = 0xfffe, code[nc++] = cmd, code[nc++] = 0;
			while (p < le && *p == (argc ? ',' : ':'))
			{
				if (argc >= 16 || !g4_hex (p + 1, le, &a, &p))
					return ERROR0 (ERR_INVALID_DATA, "Gen4 text: bad variable argument in entry %u\n", entry);
				code[nc++] = a, argc++;
			}
			if (p >= le || *p != '}')
				return ERROR0 (ERR_INVALID_DATA, "Gen4 text: unterminated variable in entry %u\n", entry);
			code[2] = argc;
			q = p + 1;
		}
		else
		{
			uint cp;
			if (c < 0x80)
				cp = c, q++;
			else if ((c & 0xe0) == 0xc0 && q + 2 <= le)
				cp = (uint)(c & 31) << 6 | (q[1] & 63), q += 2;
			else if ((c & 0xf0) == 0xe0 && q + 3 <= le)
				cp = (uint)(c & 15) << 12 | (uint)(q[1] & 63) << 6 | (q[2] & 63), q += 3;
			else if ((c & 0xf8) == 0xf0 && q + 4 <= le)
				cp = (uint)(c & 7) << 18 | (uint)(q[1] & 63) << 12 | (uint)(q[2] & 63) << 6 | (q[3] & 63), q += 4;
			else
				return ERROR0 (ERR_INVALID_DATA, "Gen4 text: bad UTF-8 in entry %u\n", entry);
			const int code1 = g4_cp_to_code (cp);
			if (code1 < 0)
				return ERROR0 (ERR_INVALID_DATA, "Gen4 text: no code for U+%04X in entry %u (write it as \\uXXXX)\n", cp, entry);
			code[nc++] = (uint)code1;
		}
		if (s->n + nc > 0xfff0)
			return ERROR0 (ERR_INVALID_DATA, "Gen4 text: entry %u too long\n", entry);
		if (s->n + nc > cap)
		{
			cap = 2 * cap + nc;
			uint *tmp = REALLOC (s->w, (size_t)cap * sizeof (uint));
			if (!tmp)
				return ERR_OUT_OF_MEMORY;
			s->w = tmp;
		}
		memcpy (s->w + s->n, code, nc * sizeof (uint));
		s->n += nc;
	}
	return ERR_OK;
}

// characters -> the words as stored (with the terminator, packed when compressed)
static enumError g4_finish (g4_str_t *s, uint entry)
{
	uint *fin = MALLOC (((size_t)s->n + 4) * sizeof (uint));
	if (!fin)
		return ERR_OUT_OF_MEMORY;
	if (s->comp)
	{
		for (uint k = 0; k < s->n; k++)
			if (s->w[k] >= 0x1ff)
			{
				FREE (fin);
				return ERROR0 (ERR_INVALID_DATA, "Gen4 text: entry %u holds a code that a compressed string can't store\n", entry);
			}
		s->n = g4_pack (s->w, s->n, fin);
	}
	else
	{
		memcpy (fin, s->w, s->n * sizeof (uint));
		fin[s->n++] = 0xffff;
	}
	FREE (s->w);
	s->w = fin;
	return ERR_OK;
}

enumError EncodeGen4Text (const char *text, size_t size, u8 **bin, size_t *bin_size)
{
	enumError err = ERR_OK;
	g4_str_t *ent = 0;
	size_t nent = 0, cap = 0;
	uint seed = 0;
	const char *p = text, *end = text + size;
	while (p < end && !err)
	{
		const char *nl = memchr (p, '\n', (size_t)(end - p));
		const char *le = nl ? nl : end;
		if (le > p && le[-1] == '\r')
			le--;
		if (p == le)
			;
		else if (*p == '#')
		{
			const char *s = strstr (p, "seed=");
			if (s && s < le && !strncmp (p, "#gen4text", 9))
			{
				uint v;
				const char *nx;
				if (g4_hex (s + 5, le, &v, &nx))
					seed = v;
			}
		}
		else
		{
			const char *tab = memchr (p, '\t', (size_t)(le - p));
			if (!tab)
			{
				err = ERROR0 (ERR_INVALID_DATA, "Gen4 text: bad line\n");
				break;
			}
			if (nent >= 0xffff)
			{
				err = ERROR0 (ERR_INVALID_DATA, "Gen4 text: too many entries\n");
				break;
			}
			if (nent == cap)
			{
				const size_t ncap = cap ? 2 * cap : 256;
				g4_str_t *tmp = REALLOC (ent, ncap * sizeof (*ent));
				if (!tmp)
				{
					err = ERR_OUT_OF_MEMORY;
					break;
				}
				ent = tmp;
				cap = ncap;
			}
			g4_str_t *e = ent + nent;
			memset (e, 0, sizeof (*e));
			nent++;
			e->comp = memchr (p, ':', (size_t)(tab - p)) != 0;
			err = g4_parse_text (tab + 1, le, e, (uint)nent - 1);
			if (!err)
				err = g4_finish (e, (uint)nent - 1);
		}
		p = nl ? nl + 1 : end;
	}
	if (!err && !nent)
		err = ERROR0 (ERR_INVALID_DATA, "Gen4 text: no entries\n");
	u8 *out = 0;
	size_t on = 0;
	if (!err)
	{
		size_t total = 4 + 8 * nent;
		for (size_t i = 0; i < nent; i++)
			total += 2 * (size_t)ent[i].n;
		out = CALLOC (1, total + 16);
		if (!out)
			err = ERR_OUT_OF_MEMORY;
		on = total;
	}
	if (!err)
	{
		g4_put16 (out, (uint)nent);
		g4_put16 (out + 2, seed);
		size_t pos = 4 + 8 * nent;
		for (uint i = 0; i < nent; i++)
		{
			const g4_str_t *e = ent + i;
			uint k2 = (((seed * 0x2fd) & 0xffff) * (i + 1)) & 0xffff;
			k2 |= k2 << 16;
			g4_put32 (out + 4 + 8 * (size_t)i, (uint)pos ^ k2);
			g4_put32 (out + 8 + 8 * (size_t)i, e->n ^ k2);
			uint key = (0x91bd3 * (i + 1)) & 0xffff;
			for (uint k = 0; k < e->n; k++)
			{
				g4_put16 (out + pos, e->w[k] ^ key);
				key = (key + 0x493d) & 0xffff;
				pos += 2;
			}
		}
	}
	for (size_t i = 0; i < nent; i++)
		FREE (ent[i].w);
	FREE (ent);
	if (err)
	{
		FREE (out);
		return err;
	}
	*bin = out;
	*bin_size = on;
	return ERR_OK;
}
