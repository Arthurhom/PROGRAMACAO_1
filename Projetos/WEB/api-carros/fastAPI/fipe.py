"""Ranking de custo por cavalo usando preços da FIPE (API Parallelum)."""
import json
import os
import time
from pathlib import Path
from typing import Optional
from urllib.request import Request, urlopen

from fastapi import APIRouter, HTTPException
from fastapi.responses import FileResponse

BASE = "https://fipe.parallelum.com.br/api/v2/cars"
VALIDADE = 12 * 3600  # a FIPE muda uma vez por mês
ARQUIVO_CACHE = Path(__file__).with_name("cache_fipe.json")

# A FIPE NÃO informa potência. Confira e edite esta lista.
# (marca, nome exibido, potência em cv, termos obrigatórios, termos proibidos)
CATALOGO = [
    ("fiat", "Mobi 1.0", 74, "mobi 1.0", ""),
    ("renault", "Kwid 1.0", 71, "kwid 1.0", "tech"),
    ("fiat", "Argo 1.0", 75, "argo 1.0", ""),
    ("hyundai", "HB20 1.0", 80, "hb20 1.0", "tb tgdi hb20s hb20x"),
    ("hyundai", "HB20 1.0 Turbo", 120, "hb20 1.0 tb", "hb20s hb20x"),
    ("volkswagen", "Polo 1.0 TSI", 116, "polo 1.0 tsi", "sedan"),
    ("chevrolet", "Onix 1.0 Turbo", 116, "onix 1.0 tb", "plus sedan"),
    ("fiat", "Pulse 1.0 Turbo", 130, "pulse 1.0 turbo", ""),
    ("volkswagen", "Nivus 1.0 TSI", 128, "nivus", "gts"),
    ("fiat", "Fastback 1.3 Turbo", 185, "fastback 1.3", "abarth"),
    ("jeep", "Compass 1.3 Turbo", 185, "compass 1.3", "4xe"),
    ("toyota", "Corolla 2.0", 175, "corolla 2.0", "cross"),
    ("volkswagen", "Jetta GLI", 231, "jetta gli", ""),
]

router = APIRouter()
try:
    cache = json.loads(ARQUIVO_CACHE.read_text(encoding="utf-8"))
except (OSError, ValueError):
    cache = {}


def consultar(caminho: str):
    salvo = cache.get(caminho)
    if salvo and time.time() - salvo[0] < VALIDADE:
        return salvo[1]
    cabecalhos = {"User-Agent": "api-carros"}
    if os.getenv("FIPE_TOKEN"):
        cabecalhos["X-Subscription-Token"] = os.environ["FIPE_TOKEN"]
    with urlopen(Request(BASE + caminho, headers=cabecalhos), timeout=15) as r:
        dados = json.load(r)
    cache[caminho] = [time.time(), dados]
    ARQUIVO_CACHE.write_text(json.dumps(cache), encoding="utf-8")
    return dados


def preco_fipe(marca, ano, termos, proibidos):
    marcas = consultar("/brands")
    codigo = next(m["code"] for m in marcas if marca in m["name"].lower())
    modelos = consultar(f"/brands/{codigo}/models")
    candidatos = [
        m for m in modelos
        if all(t in m["name"].lower().split() or t in m["name"].lower() for t in termos.split())
        and not any(t in m["name"].lower().split() for t in proibidos.split())
    ]
    # limita as tentativas para economizar a cota diária
    for modelo in sorted(candidatos, key=lambda m: int(m["code"]), reverse=True)[:6]:
        base = f"/brands/{codigo}/models/{modelo['code']}/years"
        for a in consultar(base):
            if a["code"].startswith(f"{ano}-"):
                return consultar(f"{base}/{a['code']}")
    return None


@router.get("/melhores-compras")
def melhores_compras(ano: int = 2024, preco_max: Optional[float] = None, potencia_min: int = 0):
    ranking, sem_dados, falhas = [], [], 0
    for marca, nome, cv, termos, proibidos in CATALOGO:
        if cv < potencia_min:
            continue
        try:
            info = preco_fipe(marca, ano, termos, proibidos)
        except (OSError, ValueError, StopIteration):
            info, falhas = None, falhas + 1
        if not info:
            sem_dados.append(nome)
            continue
        preco = float(info["price"].replace("R$", "").replace(".", "").replace(",", ".").strip())
        if preco_max is None or preco <= preco_max:
            ranking.append({
                "carro": nome, "versao_fipe": info["model"], "codigo_fipe": info["codeFipe"],
                "referencia": info["referenceMonth"], "preco": preco,
                "potencia_cv": cv, "reais_por_cv": round(preco / cv, 2),
            })
    if falhas and not ranking:
        raise HTTPException(502, "Não foi possível consultar a FIPE (internet ou limite diário)")
    ranking.sort(key=lambda c: c["reais_por_cv"])
    return {"ano": ano, "ranking": ranking, "sem_dados": sem_dados}


@router.get("/melhores", include_in_schema=False)
def pagina_melhores():
    return FileResponse(Path(__file__).with_name("melhores.html"))
