"""Gera os arquivos de exportação (Excel e CSV) com pandas."""
import io
from datetime import date

import pandas as pd

import dados
import psn

COLUNAS_TROFEUS = [
    "Jogo", "Plataforma", "Tipo", "Troféu", "Descrição", "Grupo",
    "Conquistado", "Data", "Raridade (%)", "Raridade", "Oculto",
]


def tabela_trofeus(jogos):
    """Busca os troféus de cada jogo e junta tudo em uma tabela só.

    Demora, porque a PSN limita as consultas. O andamento aparece na janela preta.
    """
    linhas = []
    for numero, jogo in enumerate(jogos.to_dict("records"), start=1):
        print(f"({numero}/{len(jogos)}) {jogo['jogo']}")
        try:
            trofeus = psn.trofeus(jogo["id"], jogo["plataforma_api"])
        except Exception as erro:
            print(f"   não consegui baixar este jogo: {erro}")
            continue

        for t in trofeus:
            grupo = "Jogo base" if t["grupo"] == "default" else "DLC " + t["grupo"]
            linhas.append({
                "Jogo": jogo["jogo"],
                "Plataforma": jogo["plataforma"],
                "Tipo": dados.NOMES_TIPO.get(t["tipo"], t["tipo"]),
                "Troféu": t["nome"],
                "Descrição": t["descricao"],
                "Grupo": grupo,
                "Conquistado": "Sim" if t["conquistado"] else "Não",
                "Data": t["data"],
                "Raridade (%)": t["raridade"],
                "Raridade": t["raridade_nivel"],
                "Oculto": "Sim" if t["oculto"] else "Não",
            })
    return pd.DataFrame(linhas, columns=COLUNAS_TROFEUS)


def tabela_resumo_jogos(jogos):
    """A aba 'Jogos' do Excel."""
    resumo = jogos[["jogo", "plataforma", "progresso", "conquistados", "total", "platina", "ultima"]]
    return resumo.rename(columns={
        "jogo": "Jogo",
        "plataforma": "Plataforma",
        "progresso": "Progresso (%)",
        "conquistados": "Conquistados",
        "total": "Total",
        "platina": "Platina",
        "ultima": "Última atualização",
    })


def tabela_conta(conta):
    """A aba 'Conta' do Excel."""
    linhas = [
        ("ID online", conta["online_id"]),
        ("Account ID", conta["account_id"]),
        ("Nível de troféus", conta["nivel"]),
        ("Platinas", conta["trofeus"]["platina"]),
        ("Ouro", conta["trofeus"]["ouro"]),
        ("Prata", conta["trofeus"]["prata"]),
        ("Bronze", conta["trofeus"]["bronze"]),
        ("Exportado em", date.today().strftime("%d/%m/%Y")),
    ]
    return pd.DataFrame(linhas, columns=["Campo", "Valor"])


def ajustar_colunas(aba):
    """Deixa cada coluna do Excel com a largura do maior texto dela."""
    for coluna in aba.columns:
        maior = max(len(str(celula.value or "")) for celula in coluna)
        aba.column_dimensions[coluna[0].column_letter].width = min(maior + 2, 50)


def gerar_excel(jogos, conta):
    trofeus = tabela_trofeus(jogos)

    arquivo = io.BytesIO()
    with pd.ExcelWriter(arquivo, engine="openpyxl") as excel:
        trofeus.to_excel(excel, sheet_name="Troféus", index=False)
        tabela_resumo_jogos(jogos).to_excel(excel, sheet_name="Jogos", index=False)
        tabela_conta(conta).to_excel(excel, sheet_name="Conta", index=False)
        for aba in excel.sheets.values():
            ajustar_colunas(aba)
    return arquivo.getvalue()


def gerar_csv(jogos):
    trofeus = tabela_trofeus(jogos)
    # ";" e vírgula decimal para abrir direto no Excel em português
    texto = trofeus.to_csv(index=False, sep=";", decimal=",")
    return texto.encode("utf-8-sig")
