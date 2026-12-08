"""Gera o PDF do relatorio (Projeto Final - Qt Creator.pdf) a partir do relatorio.html.

1. Troca as marcas @@titulo@@ do sumario e das listas por "00" e imprime com o Chrome.
2. Le o texto de cada pagina do PDF e descobre em que pagina cada titulo caiu.
3. Preenche os numeros (a capa nao conta: folha de rosto = pagina 1) e imprime de novo.

Uso: python gerar_pdf.py
"""
import os
import re
import subprocess
import sys

PASTA = os.path.dirname(os.path.abspath(__file__))
RAIZ = os.path.abspath(os.path.join(PASTA, ".."))  # pasta "2 - Projeto Final Qt Creator"
CHROME = r"C:\Program Files\Google\Chrome\Application\chrome.exe"
PDF_FINAL = os.path.join(RAIZ, "Projeto Final - Qt Creator.pdf")
PERFIL = os.path.join(os.environ.get("TEMP", PASTA), "chrome-relatorio")


def imprimir(html, pdf):
    url = "file:///" + html.replace("\\", "/")
    subprocess.run([CHROME, "--headless=new", "--disable-gpu", "--no-pdf-header-footer",
                    "--user-data-dir=" + PERFIL, "--print-to-pdf=" + pdf, url],
                   check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)


def paginas_do_pdf(pdf):
    saida = subprocess.run([sys.executable, "-I", "-X", "utf8", os.path.join(PASTA, "ler_pdf.py"), pdf],
                           check=True, capture_output=True, text=True, encoding="utf-8").stdout
    blocos = re.split(r"--- PAGINA \d+ ---\n", saida)[1:]
    return [re.sub(r"\s+", "", b) for b in blocos]


def compacto(texto):
    return re.sub(r"\s+", "", texto)


modelo = open(os.path.join(PASTA, "relatorio.html"), encoding="utf-8").read()
marcas = re.findall(r"@@(.*?)@@", modelo)

# 1a impressao, com numeros provisorios
temporario = os.path.join(PASTA, "_temporario.html")
open(temporario, "w", encoding="utf-8").write(re.sub(r"@@(.*?)@@", "00", modelo))
imprimir(temporario, PDF_FINAL)
paginas = paginas_do_pdf(PDF_FINAL)

# O texto so e procurado depois da pagina do sumario
inicio = next(i for i, p in enumerate(paginas) if "SUMÁRIO" in p.upper()) + 1

numeros = {}
ultimo = {"Figura": inicio, "Quadro": inicio, "secao": inicio}
for marca in marcas:
    grupo = marca.split()[0] if marca.split()[0] in ("Figura", "Quadro") else "secao"
    alvo = compacto(marca)
    pagina = next((i for i in range(ultimo[grupo], len(paginas)) if alvo in paginas[i]), None)
    if pagina is None:
        sys.exit(f"Nao encontrei '{marca}' no PDF")
    ultimo[grupo] = pagina
    numeros[marca] = pagina  # indice 0 = capa (nao conta), indice 1 = folha de rosto = 1

# 2a impressao, com os numeros certos
final = re.sub(r"@@(.*?)@@", lambda m: str(numeros[m.group(1)]), modelo)
open(temporario, "w", encoding="utf-8").write(final)
imprimir(temporario, PDF_FINAL)
os.remove(temporario)

for marca in marcas:
    print(f"{numeros[marca]:>3}  {marca}")
print(f"\nPaginas: {len(paginas)} -> {PDF_FINAL}")
