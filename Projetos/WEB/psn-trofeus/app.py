"""Site de troféus da PSN. Rode com:  python app.py

Cada rota abaixo é uma página (ou um arquivo) que o navegador pode pedir.
"""
import io
import threading
import traceback
import webbrowser
from datetime import date

from flask import Flask, jsonify, redirect, render_template, request, send_file

import dados
import exportar
import psn

app = Flask(__name__)
ENDERECO = "http://localhost:5000"


@app.route("/")
def inicio():
    """Página principal (o dashboard)."""
    print("Consultando a PSN... (na primeira vez pode levar alguns segundos)")
    try:
        conta = psn.conta()
        jogos = dados.tabela_jogos(psn.jogos())
    except Exception as erro:
        traceback.print_exc()  # mostra o erro completo na janela preta
        return render_template("erro.html", erro=erro), 500

    resumo = dados.resumo_dos_jogos(jogos)
    trofeus_por_tipo = [(nome.capitalize(), qtd) for nome, qtd in conta["trofeus"].items()]
    por_plataforma = list(jogos["plataforma"].value_counts().items())
    situacao = [
        ("Completos", resumo["completos"]),
        ("Em andamento", resumo["andamento"]),
        ("Não iniciados", resumo["nao_iniciados"]),
    ]

    return render_template(
        "index.html",
        conta=conta,
        total_trofeus=sum(conta["trofeus"].values()),
        resumo=resumo,
        grafico_tipos=dados.barras(trofeus_por_tipo),
        grafico_plataformas=dados.barras(por_plataforma),
        grafico_situacao=dados.barras(situacao),
        plataformas=sorted(jogos["plataforma"].unique()),
        jogos=jogos.to_dict("records"),
    )


@app.route("/atualizar")
def atualizar():
    """Esquece o que foi guardado e consulta a PSN de novo."""
    psn.limpar_cache()
    return redirect("/")


@app.route("/api/jogos/<id_jogo>/trofeus")
def trofeus_do_jogo(id_jogo):
    """Os troféus de um jogo, em JSON. É o JavaScript da página que chama esta rota."""
    plataforma = request.args.get("plataforma", "PS5")
    try:
        lista = psn.trofeus(id_jogo, plataforma)
    except Exception as erro:
        traceback.print_exc()
        return jsonify({"erro": str(erro)}), 500
    return jsonify(dados.formatar_trofeus(lista))


@app.route("/exportar/<formato>")
def exportar_arquivo(formato):
    """Baixa um arquivo com os troféus de todos os jogos (xlsx ou csv)."""
    jogos = dados.tabela_jogos(psn.jogos())
    nome = f"trofeus-psn-{date.today()}.{formato}"

    if formato == "xlsx":
        conteudo = exportar.gerar_excel(jogos, psn.conta())
        tipo = "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet"
    elif formato == "csv":
        conteudo = exportar.gerar_csv(jogos)
        tipo = "text/csv"
    else:
        return "Formato inválido. Use xlsx ou csv.", 404

    return send_file(io.BytesIO(conteudo), mimetype=tipo, as_attachment=True, download_name=nome)


if __name__ == "__main__":
    # Abre o navegador 1 segundo depois de iniciar o servidor
    threading.Timer(1, lambda: webbrowser.open(ENDERECO)).start()
    app.run(port=5000)
