"""Tudo o que fala com a PSN fica neste arquivo.

O resto do programa só chama as funções daqui (conta, jogos e trofeus)
e recebe listas e dicionários simples.
"""
import re
from pathlib import Path

from psnawp_api import PSNAWP
from psnawp_api.models.trophies.trophy_constants import PlatformType

ARQUIVO_NPSSO = Path(__file__).parent / "npsso.txt"

# A PSN é lenta (a biblioteca espera 3 segundos entre cada consulta), então
# guardamos os resultados aqui. O botão "Atualizar dados" do site limpa isto.
guardado = {}

# Nome em português para a raridade de cada troféu
RARIDADES = {
    "ULTRA_RARE": "Ultra rara",
    "VERY_RARE": "Muito rara",
    "RARE": "Rara",
    "COMMON": "Comum",
}

_usuario = None


def limpar_cache():
    guardado.clear()


def usuario():
    """Faz o login na PSN (só na primeira vez) e devolve a sua conta."""
    global _usuario
    if _usuario is None:
        if not ARQUIVO_NPSSO.exists():
            raise RuntimeError("Arquivo npsso.txt não encontrado. Rode o iniciar.bat para criá-lo.")
        texto = ARQUIVO_NPSSO.read_text()
        # O NPSSO tem 64 letras e números. Se você colou o texto inteiro
        # {"npsso":"..."} do navegador, pegamos só o código.
        achado = re.search(r"[A-Za-z0-9]{64}", texto)
        npsso = achado.group(0) if achado else texto.strip()
        _usuario = PSNAWP(npsso).me()
    return _usuario


def horario_local(data):
    """Converte a data da PSN (UTC) para o horário do seu computador."""
    if data is None:
        return None
    return data.astimezone().replace(tzinfo=None)


def soma(trofeus):
    return trofeus.bronze + trofeus.silver + trofeus.gold + trofeus.platinum


def conta():
    """Dados da conta: nome, avatar, nível e quantidade de troféus."""
    if "conta" in guardado:
        return guardado["conta"]

    eu = usuario()
    resumo = eu.trophy_summary()
    dados = {
        "account_id": resumo.account_id,
        "online_id": None,
        "avatar": None,
        "plus": None,
        "nivel": resumo.trophy_level,
        "progresso_nivel": resumo.progress,
        "trofeus": {
            "platina": resumo.earned_trophies.platinum,
            "ouro": resumo.earned_trophies.gold,
            "prata": resumo.earned_trophies.silver,
            "bronze": resumo.earned_trophies.bronze,
        },
    }

    # O perfil traz o nome e o avatar. Se essa consulta falhar, ficamos só com o nome.
    try:
        perfil = eu.get_profile_legacy()["profile"]
        dados["online_id"] = perfil.get("onlineId")
        dados["plus"] = bool(perfil.get("plus"))
        avatares = perfil.get("avatarUrls") or []
        if avatares:
            dados["avatar"] = avatares[-1].get("avatarUrl")
    except Exception:
        dados["online_id"] = eu.online_id

    guardado["conta"] = dados
    return dados


def plataforma_para_consulta(titulo):
    """Jogos de PS5 usam outro serviço de troféus, então precisamos dizer qual é."""
    if titulo.np_service_name == "trophy2":
        return "PS5"
    outras = sorted(p.value for p in titulo.title_platform if p != PlatformType.PS5)
    return outras[0] if outras else "PS5"


def jogos():
    """Lista de todos os jogos que têm troféus na sua conta."""
    if "jogos" in guardado:
        return guardado["jogos"]

    lista = []
    for titulo in usuario().trophy_titles(page_size=100):
        lista.append({
            "id": titulo.np_communication_id,
            "jogo": titulo.title_name,
            "plataformas": sorted(p.value for p in titulo.title_platform),
            "plataforma_api": plataforma_para_consulta(titulo),
            "progresso": titulo.progress or 0,
            "conquistados": soma(titulo.earned_trophies),
            "total": soma(titulo.defined_trophies),
            "tem_platina": titulo.defined_trophies.platinum > 0,
            "platina_conquistada": titulo.earned_trophies.platinum > 0,
            "icone": titulo.title_icon_url,
            "ultima_atualizacao": horario_local(titulo.last_updated_datetime),
        })

    guardado["jogos"] = lista
    return lista


def trofeus(id_jogo, plataforma):
    """Todos os troféus de um jogo (base e DLCs), com o que você já conquistou."""
    chave = "trofeus-" + id_jogo
    if chave in guardado:
        return guardado[chave]

    lista = []
    consulta = usuario().trophies(
        id_jogo,
        PlatformType(plataforma),
        include_progress=True,   # traz também o que você já conquistou
        trophy_group_id="all",   # "all" = jogo base + DLCs
    )
    for t in consulta:
        raridade = t.trophy_rarity.name if t.trophy_rarity else None
        # A PSN envia a porcentagem como texto ("12.3"). Convertemos para número.
        taxa = float(t.trophy_earn_rate) if t.trophy_earn_rate not in (None, "") else None
        lista.append({
            "id": t.trophy_id,
            "nome": t.trophy_name,
            "descricao": t.trophy_detail,
            "tipo": t.trophy_type.value,
            "grupo": t.trophy_group_id,
            "oculto": bool(t.trophy_hidden),
            "icone": t.trophy_icon_url,
            "conquistado": bool(t.earned),
            "data": horario_local(t.earned_date_time),
            "raridade": taxa,
            "raridade_nivel": RARIDADES.get(raridade),
        })

    guardado[chave] = lista
    return lista
