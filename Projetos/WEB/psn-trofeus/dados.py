"""Prepara os dados com pandas para mostrar na página e exportar."""
import pandas as pd

COLUNAS_JOGOS = [
    "id", "jogo", "plataformas", "plataforma_api", "progresso", "conquistados",
    "total", "tem_platina", "platina_conquistada", "icone", "ultima_atualizacao",
]

NOMES_TIPO = {
    "platinum": "Platina",
    "gold": "Ouro",
    "silver": "Prata",
    "bronze": "Bronze",
}


def calcular_status(progresso, conquistados):
    if progresso == 100:
        return "completo"
    if conquistados == 0:
        return "nao"
    return "andamento"


def texto_platina(tem_platina, conquistada):
    if not tem_platina:
        return "Sem platina"
    return "Conquistada" if conquistada else "Pendente"


def tabela_jogos(lista_jogos):
    """Transforma a lista de jogos da PSN em uma tabela (DataFrame) pronta para usar."""
    jogos = pd.DataFrame(lista_jogos, columns=COLUNAS_JOGOS)

    jogos["plataforma"] = jogos["plataformas"].apply("/".join)
    jogos["status"] = [
        calcular_status(p, c) for p, c in zip(jogos["progresso"], jogos["conquistados"])
    ]
    jogos["platina"] = [
        texto_platina(t, c) for t, c in zip(jogos["tem_platina"], jogos["platina_conquistada"])
    ]

    # Jogos mais recentes primeiro
    jogos["ultima_atualizacao"] = pd.to_datetime(jogos["ultima_atualizacao"])
    jogos = jogos.sort_values("ultima_atualizacao", ascending=False)
    jogos["ultima"] = jogos["ultima_atualizacao"].dt.strftime("%d/%m/%Y").fillna("")
    return jogos


def resumo_dos_jogos(jogos):
    """Números que aparecem nos cartões do topo."""
    total = len(jogos)
    media = int(jogos["progresso"].mean()) if total > 0 else 0
    return {
        "total": total,
        "completos": int((jogos["status"] == "completo").sum()),
        "andamento": int((jogos["status"] == "andamento").sum()),
        "nao_iniciados": int((jogos["status"] == "nao").sum()),
        "media": media,
    }


def barras(pares):
    """Recebe [(nome, valor), ...] e calcula a largura (em %) de cada barra do gráfico."""
    maior = max([valor for _, valor in pares], default=0) or 1
    return [
        {"nome": nome, "valor": valor, "largura": round(valor / maior * 100)}
        for nome, valor in pares
    ]


def formatar_trofeus(lista):
    """Prepara os troféus de um jogo para virarem JSON (a data vira texto)."""
    resultado = []
    for t in lista:
        t = dict(t)
        t["data"] = t["data"].strftime("%d/%m/%Y %H:%M") if t["data"] else ""
        resultado.append(t)
    return resultado
