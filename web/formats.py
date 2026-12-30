#!/usr/bin/env python3
"""Writes one page per supported format, from the table in docs/FORMATS.md.

Usage: python3 web/formats.py <dist>
People searching for a file format land on its page and go on to the tools.
Also writes formats/index.html and sitemap.xml.
"""
import html, os, re, sys

SITE = "https://nintoolbox.quatricsoftware.com"
REPO = "https://github.com/quatric/nintoolbox"
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def inline(text):
    """The little Markdown that table cells use, as HTML."""
    text = html.escape(text, quote=False)
    text = re.sub(r"`([^`]+)`", r"<code>\1</code>", text)
    text = re.sub(r"\*\*([^*]+)\*\*", r"<strong>\1</strong>", text)
    text = re.sub(r"(?<![\w*])\*([^*<>]+)\*(?![\w*])", r"<em>\1</em>", text)

    def link(m):
        url = m.group(2)
        if not url.startswith("http"):
            url = f"{REPO}/blob/master/docs/{url}"
        return f'<a href="{url.replace(chr(34), "%22")}">{m.group(1)}</a>'
    return re.sub(r"\[([^\]]+)\]\(([^)\s]+)\)", link, text)


def plain(text):
    return re.sub(r"\[([^\]]+)\]\([^)]*\)|[*`]", lambda m: m.group(1) or "", text)


def slug(name):
    return re.sub(r"[^a-z0-9]+", "-", name.lower()).strip("-")


def formats():
    """slug -> (name, [(platform, decode, encode, notes)])"""
    found = {}
    for line in open(os.path.join(ROOT, "docs", "FORMATS.md"), encoding="utf-8"):
        cells = [c.strip().replace("\\|", "|") for c in re.split(r"(?<!\\)\|", line.strip())[1:-1]]
        if len(cells) < 5 or cells[0] == "Format" or set(cells[0]) <= set("-: "):
            continue
        name = plain(cells[0])
        key = slug(name)
        if key:
            found.setdefault(key, (name, []))[1].append((cells[1], cells[2], cells[3], " | ".join(cells[4:])))
    return found


def page(path, title, desc, body):
    return f"""<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>{html.escape(title)}</title>
<meta name="description" content="{html.escape(desc)}">
<link rel="canonical" href="{SITE}{path}">
<meta property="og:title" content="{html.escape(title)}">
<meta property="og:description" content="{html.escape(desc)}">
<meta property="og:url" content="{SITE}{path}">
<meta property="og:image" content="{SITE}/logo.png">
<link rel="icon" href="/favicon.ico">
<style>
:root{{color-scheme:light dark}}
@font-face{{font-family:rodin;font-display:swap;src:url(/RodinNTLGPro-DB-Extended.woff2) format("woff2")}}
@font-face{{font-family:rodin;font-display:swap;font-weight:700;src:url(/RodinNTLGPro-B-Extended.woff2) format("woff2")}}
body{{font:16px/1.6 rodin,system-ui,sans-serif;max-width:52rem;margin:0 auto;padding:1rem;overflow-wrap:anywhere}}
ul.all{{columns:14rem;padding-left:1.2rem}}
.go{{display:inline-block;border:2px solid;border-radius:999px;padding:.4rem 1.2rem;font-weight:700;text-decoration:none}}
</style>
</head>
<body>
<p><a href="/">Nintoolbox</a> &rsaquo; <a href="/formats/">File formats</a></p>
{body}
</body>
</html>
"""


def write(dist, path, text):
    out = os.path.join(dist, path)
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, "w", encoding="utf-8") as f:
        f.write(text)


def build(dist):
    found = formats()
    yes = lambda cell: "Yes" if "\u2705" in cell and "\u274c" not in cell else "No" if cell == "\u274c" else inline(cell)
    for key, (name, rows) in found.items():
        platforms = ", ".join(dict.fromkeys(plain(r[0]) for r in rows))
        can_write = any("\u2705" in r[2] for r in rows)
        verb = "open, extract and convert" if can_write else "open and extract"
        desc = f"How to {verb} {name} files ({platforms}) with Nintoolbox, free in your browser or on your computer."
        sections = "".join(
            f"<h2>{inline(platform)}</h2>\n<p>Read: {yes(dec)}<br>Write: {yes(enc)}</p>\n<p>{inline(notes)}</p>\n"
            for platform, dec, enc, notes in rows)
        body = (f"<h1>{html.escape(name)} files</h1>\n<p>{html.escape(desc)}</p>\n"
                f'<p><a class="go" href="/">Open your {html.escape(name)} file in Nintoolbox</a></p>\n{sections}'
                f'<p>Your files stay on your device. <a href="{REPO}/releases/latest">Download the desktop version</a>.</p>')
        write(dist, f"formats/{key}/index.html",
              page(f"/formats/{key}/", f"{name} files: how to {verb} them | Nintoolbox", desc, body))

    items = "".join(f'<li><a href="/formats/{key}/">{html.escape(name)}</a></li>'
                    for key, (name, _) in sorted(found.items()))
    desc = f"{len(found)} Nintendo and game file formats that Nintoolbox can open, extract and convert."
    write(dist, "formats/index.html",
          page("/formats/", "Supported file formats | Nintoolbox", desc,
               f'<h1>Supported file formats</h1>\n<p>{desc}</p>\n<ul class="all">{items}</ul>'))

    urls = ["/", "/formats/"] + [f"/formats/{key}/" for key in sorted(found)]
    write(dist, "sitemap.xml",
          '<?xml version="1.0" encoding="UTF-8"?>\n<urlset xmlns="http://www.sitemaps.org/schemas/sitemap/0.9">\n'
          + "".join(f"  <url><loc>{SITE}{u}</loc></url>\n" for u in urls) + "</urlset>\n")
    print(f"{len(found)} format pages")


if __name__ == "__main__":
    build(sys.argv[1])
