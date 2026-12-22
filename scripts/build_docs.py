#!/usr/bin/env python3
import argparse
import html
import re
import shutil
import sys
from pathlib import Path

import markdown

ROOT = Path(__file__).resolve().parents[1]
LANGS = {"en": "English", "it": "Italiano", "fr": "Français", "es": "Español", "pt": "Português", "de": "Deutsch", "ja": "日本語", "zh": "简体中文"}
FLAGS = {"en": "🇬🇧", "it": "🇮🇹", "fr": "🇫🇷", "es": "🇪🇸", "de": "🇩🇪", "pt": "🇵🇹", "ja": "🇯🇵", "zh": "🇨🇳"}

CSS = """
:root{--red:#ee1515;--red-d:#c40f0f;--yellow:#ffde00;--ink:#212121;--bg:#fff;--soft:#f2f2f2;--fg:#212121;--muted:#6b6b6b;--line:#e2e2e2;--code:#f6f6f6;--link:#c40f0f}
@media(prefers-color-scheme:dark){:root{--bg:#181818;--soft:#232323;--fg:#ececec;--muted:#a0a0a0;--line:#333;--code:#202020;--link:#ff6b6b}}
*{box-sizing:border-box}
html{scroll-padding-top:5rem}
body{margin:0;background:var(--bg);color:var(--fg);font:16px/1.7 "Helvetica Neue",Helvetica,Arial,system-ui,sans-serif}
header{position:sticky;top:0;z-index:5;height:3.6rem;background:var(--red);display:flex;align-items:center;padding:0 1.5rem;box-shadow:0 2px 6px #0003}
.brand{display:flex;align-items:center;gap:.7rem;color:#fff;text-decoration:none;font-weight:800;font-size:1.15rem;letter-spacing:.02em}
.ball{width:28px;height:28px;flex:none;border-radius:50%;border:3px solid #fff;background:linear-gradient(transparent 0 42%,#fff 42% 58%,transparent 58%);position:relative}
.ball:after{content:"";position:absolute;left:50%;top:50%;width:9px;height:9px;margin:-4.5px;border-radius:50%;background:var(--red);border:3px solid #fff}
header .lang{margin-left:auto;position:relative;font-size:.9rem;color:#fff}
header .lang summary{list-style:none;cursor:pointer;background:#0003;padding:.3rem .9rem;border-radius:99px;user-select:none}
header .lang summary::-webkit-details-marker{display:none}
header .lang summary:after{content:" \25BE"}
header .lang ul{position:absolute;right:0;top:2.4rem;margin:0;padding:.4rem;list-style:none;background:var(--bg);color:var(--fg);border-radius:.7rem;box-shadow:0 4px 16px #0004;min-width:11rem}
header .lang li a,header .lang li strong{display:block;padding:.35rem .8rem;border-radius:.5rem;text-decoration:none;color:var(--fg)}
header .lang li a:hover{background:var(--soft)}
header .lang li strong{background:var(--yellow);color:#212121}
.layout{display:flex;align-items:flex-start;max-width:78rem;margin:0 auto}
nav{width:280px;flex:none;position:sticky;top:3.6rem;height:calc(100vh - 3.6rem);overflow:auto;padding:1.5rem 1rem 2rem 1.5rem;font-size:.92rem}
nav h4{margin:1.4rem 0 .4rem;font-size:.72rem;letter-spacing:.08em;text-transform:uppercase;color:var(--muted)}
nav h4:first-child{margin-top:0}
nav details{margin:.2rem 0}
nav summary{cursor:pointer;padding:.3rem .5rem;font-weight:700;color:var(--muted);text-transform:uppercase;font-size:.72rem;letter-spacing:.08em}
nav details details{margin-left:.8rem}
nav details details summary{text-transform:none;letter-spacing:0;font-size:.85rem}
nav details ul{margin-left:.3rem}
nav ul{list-style:none;margin:0;padding:0}
nav li a{display:block;padding:.28rem .75rem;border-radius:99px;color:var(--fg);text-decoration:none}
nav li a:hover{background:var(--soft)}
nav li a.cur{background:var(--yellow);color:#212121;font-weight:700}
main{flex:1;min-width:0;max-width:50rem;padding:2rem 2rem 4rem 3rem}
a{color:var(--link)}
h1,h2,h3{line-height:1.25;color:var(--fg)}
h1{font-size:2.3rem;font-weight:800;margin:.2rem 0 1.5rem}
h1:after{content:"";display:block;width:3.5rem;height:6px;margin-top:.8rem;border-radius:3px;background:var(--red)}
h2{font-size:1.5rem;font-weight:800;margin-top:2.6rem}
h3{font-size:1.15rem;font-weight:700;margin-top:1.8rem}
table{border-collapse:collapse;display:block;overflow:auto;font-size:.95rem}
th{text-align:left;background:var(--soft);font-weight:700}
th,td{border-bottom:1px solid var(--line);padding:.5rem .8rem}
code{background:var(--code);padding:.1em .35em;border-radius:5px;font-size:.9em}
pre{background:var(--code);padding:1rem 1.2rem;border-radius:10px;overflow:auto;line-height:1.5;border:1px solid var(--line)}
pre code{background:none;padding:0}
blockquote{margin:1.4rem 0;padding:.4rem 1.2rem;background:var(--soft);border-left:5px solid var(--yellow);border-radius:0 10px 10px 0}
blockquote p{margin:.5rem 0}
hr{border:0;border-top:1px solid var(--line);margin:2rem 0}
pre.mermaid{background:none;border:0;text-align:center}
.pager{display:flex;justify-content:space-between;gap:1rem;margin-top:3.5rem;padding-top:1.5rem;border-top:1px solid var(--line)}
.pager a{padding:.55rem 1.3rem;background:var(--soft);color:var(--fg);text-decoration:none;border-radius:99px;font-weight:700;font-size:.92rem}
.pager a:hover{background:var(--yellow);color:#212121}
@media(max-width:850px){.layout{display:block}nav{position:static;width:auto;height:auto}main{padding:1rem 1.2rem 3rem}}
"""


def pygments_css():
    from pygments.formatters import HtmlFormatter
    light = HtmlFormatter(style="default").get_style_defs(".codehilite")
    dark = HtmlFormatter(style="github-dark").get_style_defs(".codehilite")
    return light + "\n@media(prefers-color-scheme:dark){\n" + dark + "\n}\n.codehilite{background:none!important}"


def title_of(text, fallback):
    m = re.search(r"^#\s+(.+)$", text, re.M)
    return m.group(1).strip() if m else fallback


def sort_key(p):
    return (len(p.parts) > 1, p.parts[:-1], p.name)


def section_title(name, lang):
    return name


def rewrite_links(src, rel_dir):
    def fix(m):
        url = m.group(2)
        if re.match(r"^[a-z]+:|^#|^/", url):
            return m.group(0)
        path, _, frag = url.partition("#")
        if path.endswith(".md"):
            path = path[:-3] + ".html"
        return m.group(1) + path + ("#" + frag if frag else "") + m.group(3)
    return re.sub(r'(<a\s[^>]*href=")([^"]+)(")', fix, src)


def slugify(value, separator):
    value = re.sub(r"[^\w\- ]", "", value.strip().lower())
    return re.sub(r"\s", separator, value)


def render(md_text):
    diagrams = []

    def stash(m):
        diagrams.append(m.group(1))
        return f"\n\nMERMAIDSLOT{len(diagrams) - 1}END\n\n"

    md_text = re.sub(r"^```mermaid\n(.*?)^```", stash, md_text, flags=re.S | re.M)
    md = markdown.Markdown(
        extensions=["tables", "fenced_code", "toc", "sane_lists", "attr_list", "codehilite"],
        extension_configs={
            "toc": {"permalink": False, "slugify": slugify},
            "codehilite": {"guess_lang": False, "css_class": "codehilite"},
        },
    )
    body = md.convert(md_text)
    for i, d in enumerate(diagrams):
        body = body.replace(f"<p>MERMAIDSLOT{i}END</p>", '<pre class="mermaid">' + html.escape(d) + "</pre>")
    return body


def nav_html(lang, pages, current, depth):
    up = "../" * depth
    tree = {"pages": [], "children": {}}
    for p, title in pages:
        node = tree
        for part in p.parts[:-1]:
            node = node["children"].setdefault(part, {"pages": [], "children": {}})
        node["pages"].append((p, title))

    def contains(node):
        return any(p == current for p, _ in node["pages"]) or any(contains(c) for c in node["children"].values())

    def render(node, level):
        out = []
        if node["pages"]:
            out.append("<ul>")
            for p, title in node["pages"]:
                cur = ' class="cur"' if p == current else ""
                out.append(f'<li><a{cur} href="{up}{p.with_suffix(".html")}">{html.escape(title)}</a></li>')
            out.append("</ul>")
        for name, child in node["children"].items():
            opened = " open" if contains(child) else ""
            out.append(f'<details class="l{level}" open><summary>{html.escape(name)}</summary>')
            out.extend(render(child, level + 1))
            out.append("</details>")
        return out

    return "\n".join(render(tree, 0))


def header_html(lang, up, page=None):
    items = []
    for code, label in LANGS.items():
        flag = FLAGS.get(code, "")
        if code == lang:
            items.append(f"<li><strong>{flag} {label}</strong></li>")
        else:
            target = page.with_suffix(".html") if page and (ROOT / "docs" / "md" / code / page).exists() else "index.html"
            items.append(f'<li><a href="{up}../{code}/{target}">{flag} {label}</a></li>')
    current = f"{FLAGS.get(lang, '')} {LANGS.get(lang, lang)}"
    return (f'<a class="brand" href="{up}index.html"><span class="ball"></span>Pokélib docs</a>'
            f'<details class="lang"><summary>{current}</summary><ul>{"".join(items)}</ul></details>')


PAGE = """<!DOCTYPE html>
<html lang="{lang}">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>{title} · Pokélib</title>
<link rel="stylesheet" href="{up}assets/style.css">
</head>
<body>
<header>{header}</header>
<div class="layout">
<nav>{nav}</nav>
<main>
{body}
{pager}
</main>
</div>
<script type="module">
import mermaid from "https://cdn.jsdelivr.net/npm/mermaid@11/dist/mermaid.esm.min.mjs";
const dark = matchMedia("(prefers-color-scheme: dark)").matches;
mermaid.initialize({{startOnLoad: true, theme: dark ? "dark" : "default"}});
</script>
</body>
</html>
"""


def build_lang(md_root, out_root, lang):
    src = md_root / lang
    files = sorted((p.relative_to(src) for p in src.rglob("*.md")), key=sort_key)
    texts = {p: (src / p).read_text(encoding="utf-8") for p in files}
    pages = [(p, title_of(texts[p], p.stem)) for p in files]
    for i, (p, title) in enumerate(pages):
        depth = len(p.parts) - 1
        up = "../" * depth
        body = rewrite_links(render(texts[p]), p.parent)
        prev_l = f'<a href="{up}{pages[i-1][0].with_suffix(".html")}">← {html.escape(pages[i-1][1])}</a>' if i else "<span></span>"
        next_l = f'<a href="{up}{pages[i+1][0].with_suffix(".html")}">{html.escape(pages[i+1][1])} →</a>' if i + 1 < len(pages) else "<span></span>"
        page = PAGE.format(
            lang=lang,
            title=html.escape(title),
            up=up + "../",
            header=header_html(lang, up, p),
            nav=nav_html(lang, pages, p, depth),
            body=body,
            pager=f'<div class="pager">{prev_l}{next_l}</div>',
        )
        target = out_root / lang / p.with_suffix(".html")
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text(page, encoding="utf-8")
        if p.name == "00-index.md" and depth == 0:
            (out_root / lang / "index.html").write_text(page, encoding="utf-8")
    return len(pages)


def main():
    ap = argparse.ArgumentParser(description="Generate docs/html from docs/md")
    ap.add_argument("--md", type=Path, default=ROOT / "docs" / "md")
    ap.add_argument("--out", type=Path, default=ROOT / "docs" / "html")
    args = ap.parse_args()
    if args.out.exists():
        shutil.rmtree(args.out)
    (args.out / "assets").mkdir(parents=True)
    (args.out / "assets" / "style.css").write_text(CSS + pygments_css(), encoding="utf-8")
    langs = [d.name for d in sorted(args.md.iterdir()) if d.is_dir()]
    for lang in langs:
        LANGS.setdefault(lang, lang)
    total = sum(build_lang(args.md, args.out, lang) for lang in langs)
    first = "en" if "en" in langs else langs[0]
    (args.out / "index.html").write_text(
        f'<!DOCTYPE html><meta charset="utf-8"><meta http-equiv="refresh" content="0;url={first}/index.html">'
        f'<a href="{first}/index.html">Pokélib docs</a>',
        encoding="utf-8",
    )
    print(f"{total} pages in {args.out}")


if __name__ == "__main__":
    sys.exit(main())
