"""Tạo file Word mẫu cho pandoc từ reference.docx mặc định: Times New Roman 12 pt, giãn dòng 1,3,
lề 3/2/2,5 cm, đoạn căn đều có thụt đầu dòng, tiêu đề đen, mỗi chương sang trang mới.
Dùng: python mkref.py <reference.docx mặc định> <file mẫu ra>, hoặc import make_ref."""
import re, shutil, sys, zipfile

TNR = 'w:ascii="Times New Roman" w:hAnsi="Times New Roman" w:eastAsia="Times New Roman" w:cs="Times New Roman"'

def style_block(s, sid):
    i = s.index(f'w:styleId="{sid}"')
    a = s.rindex('<w:style ', 0, i)
    b = s.index('</w:style>', i) + len('</w:style>')
    return a, b

def set_style(s, sid, ppr, rpr):
    a, b = style_block(s, sid)
    blk = s[a:b]
    blk = re.sub(r'<w:pPr>.*?</w:pPr>', '', blk, flags=re.S)
    blk = re.sub(r'<w:rPr>.*?</w:rPr>', '', blk, flags=re.S)
    blk = blk.replace('</w:style>', f'<w:pPr>{ppr}</w:pPr><w:rPr>{rpr}</w:rPr></w:style>')
    return s[:a] + blk + s[b:]

def make_ref(src, dst):
    with zipfile.ZipFile(src) as z:
        files = {n: z.read(n) for n in z.namelist()}

    s = files['word/styles.xml'].decode('utf8')
    s = re.sub(r'<w:rFonts [^>]*/>', f'<w:rFonts {TNR} />', s)
    s = re.sub(r'<w:color [^>]*/>', '<w:color w:val="000000" />', s)
    s = s.replace('<w:lang w:val="en-US" w:eastAsia="zh-CN" w:bidi="ar-SA" />', '<w:lang w:val="vi-VN" />')
    s = s.replace('<w:spacing w:after="200" />', '<w:spacing w:after="120" w:line="312" w:lineRule="auto" />')
    body = '<w:spacing w:before="0" w:after="120" w:line="312" w:lineRule="auto" /><w:ind w:firstLine="425" /><w:jc w:val="both" />'
    s = set_style(s, 'BodyText', body, '')
    s = set_style(s, 'Compact', '<w:spacing w:before="20" w:after="20" w:line="264" w:lineRule="auto" /><w:ind w:firstLine="0" /><w:jc w:val="left" />', '')
    head = lambda before, after, jc, sz, lvl: (
        f'<w:keepNext /><w:keepLines /><w:spacing w:before="{before}" w:after="{after}" /><w:jc w:val="{jc}" /><w:outlineLvl w:val="{lvl}" />',
        f'<w:rFonts {TNR} /><w:b /><w:bCs /><w:color w:val="000000" /><w:sz w:val="{sz}" /><w:szCs w:val="{sz}" />')
    h1p, h1r = head(240, 360, 'center', 32, 0)
    s = set_style(s, 'Heading1', '<w:pageBreakBefore />' + h1p, h1r)
    s = set_style(s, 'Heading2', *head(360, 120, 'left', 28, 1))
    s = set_style(s, 'Heading3', *head(240, 120, 'left', 26, 2))
    s = set_style(s, 'Caption', '<w:spacing w:before="60" w:after="200" /><w:ind w:firstLine="0" /><w:jc w:val="center" />',
                  '<w:sz w:val="22" /><w:szCs w:val="22" />')
    s = set_style(s, 'TableCaption', '<w:keepNext /><w:spacing w:before="200" w:after="60" /><w:jc w:val="center" />', '')
    s = set_style(s, 'CaptionedFigure', '<w:keepNext /><w:jc w:val="center" />', '')
    s = set_style(s, 'Figure', '<w:jc w:val="center" />', '')
    files['word/styles.xml'] = s.encode('utf8')

    t = files['word/theme/theme1.xml'].decode('utf8')
    t = re.sub(r'<a:latin typeface="[^"]*"', '<a:latin typeface="Times New Roman"', t)
    files['word/theme/theme1.xml'] = t.encode('utf8')

    d = files['word/document.xml'].decode('utf8')
    sect = ('<w:sectPr><w:footnotePr><w:numRestart w:val="eachSect" /></w:footnotePr>'
            '<w:pgSz w:w="11906" w:h="16838" />'
            '<w:pgMar w:top="1418" w:right="1134" w:bottom="1418" w:left="1701" w:header="709" w:footer="709" w:gutter="0" />'
            '</w:sectPr>')
    d = re.sub(r'<w:sectPr>.*?</w:sectPr>', sect, d, flags=re.S)
    files['word/document.xml'] = d.encode('utf8')

    with zipfile.ZipFile(dst, 'w', zipfile.ZIP_DEFLATED) as z:
        for n, b in files.items():
            z.writestr(n, b)


if __name__ == '__main__':
    make_ref(sys.argv[1], sys.argv[2])
