#!/usr/bin/env python3
"""Turn one of the Tourmaline Markdown docs into a printable HTML page.

    python3 dev_scripts/tourmaline/md2html.py docs/tourmaline/X.md out.html

Knows only what the docs use: headings, paragraphs, lists (one level of nesting),
tables, code blocks, `code` and **bold**. Print the HTML to PDF with a browser,
e.g. msedge --headless --print-to-pdf=out.pdf out.html
"""
import html
import re
import sys

CSS = '''
@page { size: A4; margin: 18mm 16mm; }
body { font-family: "Segoe UI", Arial, sans-serif; font-size: 10.5pt; line-height: 1.45; color: #1d1a26; }
h1 { font-size: 22pt; color: #5b2a86; border-bottom: 3px solid #c04a9a; padding-bottom: 6px; margin-top: 0; }
h2 { font-size: 15pt; color: #5b2a86; margin-top: 26px; border-bottom: 1px solid #d9c9e8; padding-bottom: 3px; page-break-after: avoid; }
h3 { font-size: 12pt; color: #3a6f5e; margin-top: 18px; page-break-after: avoid; }
h4 { font-size: 11pt; color: #3a6f5e; margin-top: 14px; page-break-after: avoid; }
table { border-collapse: collapse; margin: 8px 0 12px; width: 100%; page-break-inside: avoid; }
th, td { border: 1px solid #cbbfd8; padding: 4px 7px; vertical-align: top; text-align: left; }
th { background: #efe6f6; }
tr:nth-child(even) td { background: #faf7fc; }
code { font-family: Consolas, monospace; font-size: 9.5pt; background: #f1ecf5; padding: 0 3px; border-radius: 3px; }
pre { background: #231d30; color: #f0eaf8; padding: 9px 11px; border-radius: 6px; font-size: 9pt; line-height: 1.35; page-break-inside: avoid; white-space: pre-wrap; }
pre code { background: none; color: inherit; padding: 0; }
li { margin: 2px 0; }
'''


def inline(text):
    text = re.sub(r'\*\*(.+?)\*\*', '\x01\\1\x02', text)  # bold may wrap `code`
    parts = re.split(r'(`[^`]*`)', text)
    out = []
    for p in parts:
        if p.startswith('`') and p.endswith('`') and len(p) > 1:
            out.append('<code>%s</code>' % html.escape(p[1:-1]))
        else:
            out.append(html.escape(p))
    return ''.join(out).replace('\x01', '<strong>').replace('\x02', '</strong>')


def convert(md):
    lines = md.split('\n')
    out = []
    i = 0
    title = 'Dokument'
    while i < len(lines):
        line = lines[i]
        if line.startswith('```'):
            j = i + 1
            code = []
            while j < len(lines) and not lines[j].startswith('```'):
                code.append(lines[j])
                j += 1
            out.append('<pre><code>%s</code></pre>' % html.escape('\n'.join(code)))
            i = j + 1
            continue
        m = re.match(r'^(#{1,4}) (.*)$', line)
        if m:
            level = len(m.group(1))
            if level == 1:
                title = m.group(2)
            out.append('<h%d>%s</h%d>' % (level, inline(m.group(2)), level))
            i += 1
            continue
        if line.startswith('|'):
            rows = []
            while i < len(lines) and lines[i].startswith('|'):
                rows.append([c.strip() for c in lines[i].strip().strip('|').split('|')])
                i += 1
            head, body = rows[0], [r for r in rows[1:] if not all(re.fullmatch(r':?-+:?', c) for c in r)]
            t = ['<table>']
            if any(head):
                t.append('<tr>' + ''.join('<th>%s</th>' % inline(c) for c in head) + '</tr>')
            for r in body:
                t.append('<tr>' + ''.join('<td>%s</td>' % inline(c) for c in r) + '</tr>')
            t.append('</table>')
            out.append('\n'.join(t))
            continue
        if re.match(r'^(\s*)([-*]|\d+\.) ', line):
            ordered = bool(re.match(r'^\d+\. ', line))
            tag = 'ol' if ordered else 'ul'
            items = []
            while i < len(lines) and re.match(r'^(\s*)([-*]|\d+\.) ', lines[i]):
                m2 = re.match(r'^(\s*)([-*]|\d+\.) (.*)$', lines[i])
                items.append((len(m2.group(1)) > 0, m2.group(3)))
                i += 1
            res = ['<%s>' % tag]
            open_sub = False
            for nested, text in items:
                if nested and not open_sub:
                    res[-1] = res[-1][:-5] if res[-1].endswith('</li>') else res[-1]
                    res.append('<ul>')
                    open_sub = True
                if not nested and open_sub:
                    res.append('</ul></li>')
                    open_sub = False
                res.append('<li>%s</li>' % inline(text))
            if open_sub:
                res.append('</ul></li>')
            res.append('</%s>' % tag)
            out.append('\n'.join(res))
            continue
        if line.strip() == '':
            i += 1
            continue
        para = []
        while i < len(lines) and lines[i].strip() and not re.match(r'^(#|\||```|\s*([-*]|\d+\.) )', lines[i]):
            para.append(lines[i])
            i += 1
        out.append('<p>%s</p>' % inline(' '.join(para)))
    return ('<!DOCTYPE html>\n<html lang="de"><head><meta charset="utf-8"><title>%s</title><style>%s</style></head>\n'
            '<body>\n%s\n</body></html>\n' % (html.escape(title), CSS, '\n'.join(out)))


if __name__ == '__main__':
    src, dst = sys.argv[1], sys.argv[2]
    with open(src, encoding='utf-8') as f:
        page = convert(f.read())
    with open(dst, 'w', encoding='utf-8') as f:
        f.write(page)
