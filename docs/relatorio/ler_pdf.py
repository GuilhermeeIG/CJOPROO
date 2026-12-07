"""Extrai o texto de cada pagina de um PDF gerado pelo Chrome (so biblioteca padrao).
Uso: python ler_pdf.py arquivo.pdf
"""
import re
import sys
import zlib

dados = open(sys.argv[1], "rb").read()

# Todos os objetos "N 0 obj ... endobj"
objetos = {}
for m in re.finditer(rb"(\d+) 0 obj(.*?)endobj", dados, re.S):
    objetos[int(m.group(1))] = m.group(2)


def dicionario(num):
    corpo = objetos[num]
    i = corpo.find(b"stream")
    return corpo if i < 0 else corpo[:i]


def fluxo(num):
    corpo = objetos[num]
    m = re.search(rb"stream\r?\n(.*)endstream", corpo, re.S)
    bruto = m.group(1)
    if b"FlateDecode" in corpo[: corpo.find(b"stream")]:
        try:
            return zlib.decompress(bruto)
        except zlib.error:
            return zlib.decompressobj().decompress(bruto)
    return bruto


def referencia(texto, chave):
    m = re.search(rb"/" + chave + rb"\s+(\d+) 0 R", texto)
    return int(m.group(1)) if m else None


def mapa_unicode(num_fonte):
    ref = referencia(dicionario(num_fonte), b"ToUnicode")
    mapa = {}
    if ref is None:
        return mapa
    cmap = fluxo(ref).decode("latin-1")
    for bloco in re.findall(r"beginbfchar(.*?)endbfchar", cmap, re.S):
        for a, b in re.findall(r"<([0-9A-Fa-f]+)>\s*<([0-9A-Fa-f]+)>", bloco):
            mapa[int(a, 16)] = bytes.fromhex(b).decode("utf-16-be", "ignore")
    for bloco in re.findall(r"beginbfrange(.*?)endbfrange", cmap, re.S):
        for a, b, c in re.findall(r"<([0-9A-Fa-f]+)>\s*<([0-9A-Fa-f]+)>\s*<([0-9A-Fa-f]+)>", bloco):
            ini, fim, base = int(a, 16), int(b, 16), int(c, 16)
            for k in range(ini, fim + 1):
                mapa[k] = chr(base + (k - ini))
    return mapa


def paginas(num):
    d = dicionario(num)
    if re.search(rb"/Type\s*/Pages", d):
        kids = re.search(rb"/Kids\s*\[(.*?)\]", d, re.S).group(1)
        for k in re.findall(rb"(\d+) 0 R", kids):
            yield from paginas(int(k))
    else:
        yield num


raiz = referencia(dicionario(referencia(dados[dados.rfind(b"trailer"):] or b"", b"Root") or
                             int(re.search(rb"/Root (\d+) 0 R", dados).group(1))), b"Pages")

for n, pag in enumerate(paginas(raiz), start=1):
    d = dicionario(pag)
    rec = re.search(rb"/Resources\s+(\d+) 0 R", d)
    recursos = dicionario(int(rec.group(1))) if rec else d
    fontes_txt = re.search(rb"/Font\s*(<<.*?>>|\d+ 0 R)", recursos, re.S).group(1)
    if fontes_txt.endswith(b"R"):
        fontes_txt = dicionario(int(fontes_txt.split()[0]))
    fontes = {nome.decode(): mapa_unicode(int(num)) for nome, num in re.findall(rb"/(\w+)\s+(\d+) 0 R", fontes_txt)}
    conteudo = b""
    cont = re.search(rb"/Contents\s*(\[.*?\]|\d+ 0 R)", d, re.S).group(1)
    for r in re.findall(rb"(\d+) 0 R", cont):
        conteudo += fluxo(int(r)) + b"\n"
    texto, fonte = [], {}
    for tok in re.finditer(rb"/(\w+)\s+[\d.]+\s+Tf|\[(.*?)\]\s*TJ|<([0-9A-Fa-f]*)>\s*Tj|(T\*|Td|TD|Tm|ET)", conteudo, re.S):
        if tok.group(1):
            fonte = fontes.get(tok.group(1).decode(), {})
        elif tok.group(4):
            texto.append(" ")
        else:
            hexes = re.findall(rb"<([0-9A-Fa-f]*)>", tok.group(2)) if tok.group(2) is not None else [tok.group(3)]
            for h in hexes:
                h = h.decode()
                passo = 4 if len(h) % 4 == 0 else 2
                for i in range(0, len(h), passo):
                    texto.append(fonte.get(int(h[i:i + passo], 16), "?"))
    linha = re.sub(r"\s+", " ", "".join(texto)).strip()
    print(f"--- PAGINA {n} ---\n{linha}\n")
