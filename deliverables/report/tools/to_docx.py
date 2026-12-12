"""Xuất báo cáo LaTeX ra Word (build/docx/bao-cao.docx) bằng pandoc.

Cần: đã biên dịch PDF trước (latexmk), vì số hình/bảng/chương lấy từ build/main.aux;
pandoc; trên Windows có Word thì bước cuối chỉnh độ rộng cột bảng bằng postprocess.ps1.

Các bước:
1. Tách mỗi tikzpicture thành file standalone, biên dịch bằng XeLaTeX, xuất PNG 300 dpi.
2. Chép các chương (theo thứ tự \\input trong main.tex, bỏ trang bìa) sang build/docx và sửa
   những chỗ pandoc không hiểu: hình TikZ thành ảnh, thêm "Hình x.y:"/"Bảng x.y:" vào chú thích,
   bỏ dòng tiêu đề lặp của longtable, đặt độ rộng cột, \\paragraph không đánh số, \\net thành \\texttt.
3. Tạo file Word mẫu (mkref.py), chạy pandoc, rồi postprocess.ps1.

Dùng: python tools/to_docx.py [--pdf]   (--pdf: xuất thêm build/docx/bao-cao-word.pdf để xem)
Ảnh trong figures/ được chép sang; trang PDF (như schematic.pdf) được chuyển thành PNG.
Bìa, mục lục, danh mục hình/bảng làm trong Word.
"""
import os, re, shutil, struct, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
R = os.path.dirname(HERE)
OUT = os.path.join(R, 'build', 'docx')
sys.path.insert(0, HERE)
from mkref import make_ref  # noqa: E402

PANDOC = shutil.which('pandoc') or os.path.join(os.environ.get('LOCALAPPDATA', ''), 'Pandoc', 'pandoc.exe')
SKIP = {'00-bia'}

main = open(os.path.join(R, 'main.tex'), encoding='utf8').read()
pre = main[:main.index('\\begin{document}')]
doc = main[main.index('\\begin{document}'):]
# Thứ tự chương theo main.tex; giữ chỗ \appendix.
ORDER = [m.group(1) or '\\appendix' for m in re.finditer(r'\\input\{sections/([^}]*)\}|\\appendix', doc)]
ORDER = [c for c in ORDER if c not in SKIP]

# Dòng preamble cần cho hình: font, babel, toán, siunitx, màu, tikz, macro.
keep = [l for l in pre.splitlines()
        if re.match(r'\\(usepackage(\[[^]]*\])?\{(fontspec|babel|amsmath|siunitx|xcolor|tikz)\}'
                    r'|setmainfont|setmonofont|usetikzlibrary|newcommand|input\{tikz-styles\})', l.strip())]
# Kiểu TikZ dùng chung: đổi sang đường dẫn tuyệt đối vì hình được biên dịch trong build/docx.
keep = [('\\input{' + os.path.join(R, 'tikz-styles').replace('\\', '/') + '}') if 'tikz-styles' in l else l for l in keep]
macros = [l for l in keep if l.startswith('\\newcommand')]

aux_path = os.path.join(R, 'build', 'main.aux')
if not os.path.exists(aux_path):
    sys.exit('Chưa có build/main.aux: biên dịch PDF bằng latexmk trước.')
NUM = dict(re.findall(r'\\newlabel\{([^}]*)\}\{\{([^}]*)\}', open(aux_path, encoding='utf8').read()))


def number_captions(src):
    out = src
    for m in reversed(list(re.finditer(r'\\label\{((fig|tab):[^}]*)\}', src))):
        key, kind = m.group(1), m.group(2)
        c = src.rfind('\\caption{', 0, m.start())
        if c < 0 or m.start() - c > 600 or key not in NUM:
            continue
        k = c + len('\\caption{')
        out = out[:k] + ('Hình ' if kind == 'fig' else 'Bảng ') + NUM[key] + ': ' + out[k:]
    return out


def png_width_cm(path):
    with open(path, 'rb') as f:
        f.read(16)
        return struct.unpack('>I', f.read(4))[0] / 300 * 2.54


def fix_spec(m):
    """Cột l không có độ rộng thì pandoc chia rất hẹp: đổi thành p{...}."""
    env, spec = m.group(1), m.group(2)
    spec = re.sub(r'\*\{(\d+)\}\{(\w)\}', lambda k: k.group(2) * int(k.group(1)), spec)
    first = '4.6cm' if re.search(r'c{3,}', spec) else '2.6cm'
    spec = re.sub(r'(?<![A-Za-z\\])l(?![A-Za-z])', 'p{' + first + '}', spec, count=1)
    spec = re.sub(r'(?<![A-Za-z\\])l(?![A-Za-z])', 'p{3.2cm}', spec)
    return '\\begin{' + env + '}{' + spec + '}'


TIKZ = re.compile(r'\\begin\{tikzpicture\}.*?\\end\{tikzpicture\}', re.S)
fig_no = 0


def tikz_to_png(m):
    global fig_no
    fig_no += 1
    name = f'fig{fig_no:02d}'
    src = ('\\documentclass[12pt,border=6pt]{standalone}\n' + '\n'.join(keep) + '\n'
           '\\usepackage{xr}\\externaldocument{' + os.path.join(R, 'build', 'main').replace('\\', '/') + '}\n'
           '\\begin{document}\n' + m.group(0) + '\n\\end{document}\n')
    open(os.path.join(OUT, name + '.tex'), 'w', encoding='utf8').write(src)
    subprocess.run(['xelatex', '-interaction=nonstopmode', '-halt-on-error', name + '.tex'],
                   cwd=OUT, stdout=subprocess.DEVNULL, check=True)
    subprocess.run(['pdftoppm', '-r', '300', '-png', '-singlefile', name + '.pdf', name], cwd=OUT, check=True)
    width = min(png_width_cm(os.path.join(OUT, name + '.png')), 16.0)
    return '\\includegraphics[width=%.2fcm]{%s.png}' % (width, name)


FIG = os.path.join(R, 'figures')
GFX = re.compile(r'\\includegraphics(\[[^]]*\])?\{([^}]*)\}')


def figure_file(m):
    """Ảnh trong figures/: PNG chép sang build/docx; trang PDF chuyển thành PNG."""
    opts, name = m.group(1) or '', m.group(2)
    if re.match(r'fig\d+\.png$', name):          # hình TikZ vừa xuất
        return m.group(0)
    page = re.search(r'page=(\d+)', opts)
    if name.endswith('.pdf'):
        n = page.group(1) if page else '1'
        out = f'{os.path.splitext(name)[0]}-p{n}'
        subprocess.run(['pdftoppm', '-r', '150', '-png', '-singlefile', '-f', n, '-l', n,
                        os.path.join(FIG, name), os.path.join(OUT, out)], check=True)
        return '\\includegraphics[width=16cm]{%s.png}' % out
    shutil.copy(os.path.join(FIG, name), os.path.join(OUT, name))
    return '\\includegraphics[width=14cm]{%s}' % name


# Trích dẫn: số thứ tự lấy theo build/main.bbl (biblatex, sorting=none), nội dung lấy từ refs.bib.
BBL = os.path.join(R, 'build', 'main.bbl')
CITE_NO = {}
if os.path.exists(BBL):
    for k in re.findall(r'\\entry\{([^}]*)\}', open(BBL, encoding='utf8').read()):
        CITE_NO.setdefault(k, len(CITE_NO) + 1)


def cite_text(m):
    ns = sorted(CITE_NO.get(k.strip(), 0) for k in m.group(1).split(','))
    parts, i = [], 0
    while i < len(ns):
        j = i
        while j + 1 < len(ns) and ns[j + 1] == ns[j] + 1:
            j += 1
        parts.append(f'[{ns[i]}]' if j - i < 2 else f'[{ns[i]}]--[{ns[j]}]')
        if 0 < j - i < 2:
            parts.append(f'[{ns[j]}]')
        i = j + 1
    return ', '.join(parts)


def bibliography(_m):
    bib = open(os.path.join(R, 'refs.bib'), encoding='utf8').read()
    ent = {}
    for key, body in re.findall(r'@\w+\{([^,]+),(.*?)\n\}', bib, flags=re.S):
        f = {k: v.replace('{', '').replace('}', '') for k, v in
             re.findall(r'(\w+)\s*=\s*\{((?:[^{}]|\{[^{}]*\})*)\}', body)}
        bits = [f.get('author', ''), '\\textit{' + f.get('title', '') + '}']
        if 'version' in f:
            bits.append('phiên bản ' + f['version'])
        bits += [f[k] for k in ('howpublished', 'note') if k in f]
        d = f.get('date', f.get('year', ''))
        d = re.sub(r'^(\d{4})-(\d{2})$', lambda x: f'tháng {int(x.group(2))} {x.group(1)}', d).replace('/', '--')
        if d:
            bits.append(d)
        line = ', '.join(b for b in bits if b) + '.'
        if 'url' in f:
            line += ' Địa chỉ: \\url{' + f['url'] + '}'
        ent[key] = line
    rows = sorted((n, k) for k, n in CITE_NO.items())
    return '\\chapter*{Tài liệu tham khảo}\n\n' + '\n\n'.join(f'[{n}] {ent.get(k, k)}' for n, k in rows) + '\n'


os.makedirs(OUT, exist_ok=True)
for ch in ORDER:
    if ch == '\\appendix':
        continue
    src = open(os.path.join(R, 'sections', ch + '.tex'), encoding='utf8').read()
    src = number_captions(src)
    src = src.replace('\\paragraph{', '\\paragraph*{')
    src = re.sub(r'\\begin\{(longtable|tabularx\}\{\\textwidth|tabular)\}\{((?:[^{}]|\{[^{}]*\})*)\}', fix_spec, src)
    src = TIKZ.sub(tikz_to_png, src)
    src = GFX.sub(figure_file, src)
    src = re.sub(r'\\endfirsthead.*?\\endhead', r'\\endhead', src, flags=re.S)
    src = re.sub(r'\\net\{([^}]*)\}', r'\\texttt{\1}', src)
    src = re.sub(r'~?\\cite\{([^}]*)\}', lambda m: '~' + cite_text(m), src)
    src = re.sub(r'\\printbibliography(\[[^]]*\])?', bibliography, src)
    open(os.path.join(OUT, ch + '.tex'), 'w', encoding='utf8').write(src)

body = ('\\documentclass{report}\n' + '\n'.join(macros) + '\n\\begin{document}\n'
        + ''.join(c + '\n' if c == '\\appendix' else f'\\input{{{c}}}\n' for c in ORDER)
        + '\\end{document}\n')
open(os.path.join(OUT, 'main_docx.tex'), 'w', encoding='utf8').write(body)

ref_default = os.path.join(OUT, 'reference-default.docx')
with open(ref_default, 'wb') as f:
    f.write(subprocess.run([PANDOC, '--print-default-data-file', 'reference.docx'],
                           check=True, capture_output=True).stdout)
ref = os.path.join(OUT, 'reference.docx')
make_ref(ref_default, ref)

docx = os.path.join(OUT, 'bao-cao.docx')
subprocess.run([PANDOC, 'main_docx.tex', '-f', 'latex', '-t', 'docx', '--reference-doc', ref,
                '--number-sections', '-o', docx], cwd=OUT, check=True)

if os.name == 'nt':
    args = ['powershell.exe', '-NoProfile', '-ExecutionPolicy', 'Bypass',
            '-File', os.path.join(HERE, 'postprocess.ps1'), '-Docx', docx]
    if '--pdf' in sys.argv:
        args += ['-Pdf', os.path.join(OUT, 'bao-cao-word.pdf')]
    subprocess.run(args, check=True)
print(f'{fig_no} hình -> {docx}')
