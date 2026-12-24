"""
API de Carros (FastAPI)

Instalar:  pip install fastapi uvicorn
Rodar:     uvicorn api_carros:app --reload
Docs:      http://127.0.0.1:8000/docs
"""
from html import escape
from pathlib import Path
from typing import Optional

from fastapi import FastAPI, HTTPException, Response
from fastapi.responses import FileResponse
from pydantic import BaseModel, Field, computed_field

app = FastAPI(title="API de Carros")


class CarroEntrada(BaseModel):
    marca: str = Field(min_length=1)
    modelo: str = Field(min_length=1)
    ano: int = Field(ge=1886, le=2027)
    cor: str = Field(min_length=1)
    preco: float = Field(gt=0)
    categoria: str
    motor: str
    potencia_cv: int = Field(gt=0)
    combustivel: str
    cambio: str
    portas: int = Field(ge=2, le=5)
    quilometragem: int = Field(ge=0)
    foto_url: Optional[str] = None  # link de uma foto real (opcional)


class Carro(CarroEntrada):
    id: int

    @computed_field
    @property
    def imagem_url(self) -> str:
        return self.foto_url or f"/carros/{self.id}/imagem"


# "Banco de dados" em memória: os dados se perdem ao reiniciar o servidor
carros: dict[int, Carro] = {
    1: Carro(id=1, marca='Fiat', modelo='Argo', ano=2023, cor='Vermelho', preco=82000, categoria='Hatch', motor='1.0', potencia_cv=75, combustivel='Flex', cambio='Manual', portas=4, quilometragem=18000),
    2: Carro(id=2, marca='Volkswagen', modelo='Polo', ano=2024, cor='Branco', preco=95000, categoria='Hatch', motor='1.0 Turbo', potencia_cv=116, combustivel='Flex', cambio='Automático', portas=4, quilometragem=9000),
    3: Carro(id=3, marca='Chevrolet', modelo='Onix', ano=2022, cor='Prata', preco=78000, categoria='Hatch', motor='1.0', potencia_cv=82, combustivel='Flex', cambio='Manual', portas=4, quilometragem=31000),
    4: Carro(id=4, marca='Hyundai', modelo='HB20', ano=2023, cor='Azul', preco=84000, categoria='Hatch', motor='1.0', potencia_cv=80, combustivel='Flex', cambio='Manual', portas=4, quilometragem=22000),
    5: Carro(id=5, marca='Toyota', modelo='Corolla', ano=2024, cor='Preto', preco=150000, categoria='Sedã', motor='2.0', potencia_cv=175, combustivel='Flex', cambio='Automático', portas=4, quilometragem=12000),
    6: Carro(id=6, marca='Honda', modelo='Civic', ano=2021, cor='Cinza', preco=135000, categoria='Sedã', motor='2.0', potencia_cv=155, combustivel='Flex', cambio='Automático', portas=4, quilometragem=45000),
    7: Carro(id=7, marca='Jeep', modelo='Compass', ano=2023, cor='Branco', preco=160000, categoria='SUV', motor='1.3 Turbo', potencia_cv=185, combustivel='Flex', cambio='Automático', portas=4, quilometragem=27000),
    8: Carro(id=8, marca='Volkswagen', modelo='T-Cross', ano=2024, cor='Cinza', preco=130000, categoria='SUV', motor='1.0 Turbo', potencia_cv=128, combustivel='Flex', cambio='Automático', portas=4, quilometragem=8000),
    9: Carro(id=9, marca='Hyundai', modelo='Creta', ano=2022, cor='Prata', preco=115000, categoria='SUV', motor='1.0 Turbo', potencia_cv=120, combustivel='Flex', cambio='Automático', portas=4, quilometragem=36000),
    10: Carro(id=10, marca='Fiat', modelo='Toro', ano=2023, cor='Vermelho', preco=145000, categoria='Picape', motor='1.3 Turbo', potencia_cv=185, combustivel='Flex', cambio='Automático', portas=4, quilometragem=29000),
    11: Carro(id=11, marca='Toyota', modelo='Hilux', ano=2022, cor='Preto', preco=240000, categoria='Picape', motor='2.8', potencia_cv=204, combustivel='Diesel', cambio='Automático', portas=4, quilometragem=52000),
    12: Carro(id=12, marca='BYD', modelo='Dolphin', ano=2024, cor='Azul', preco=145000, categoria='Hatch', motor='Elétrico', potencia_cv=95, combustivel='Elétrico', cambio='Automático', portas=4, quilometragem=6000),
}
proximo_id = len(carros) + 1


def buscar(carro_id: int) -> Carro:
    if carro_id not in carros:
        raise HTTPException(status_code=404, detail="Carro não encontrado")
    return carros[carro_id]


@app.get("/carros", response_model=list[Carro])
def listar(
    marca: Optional[str] = None,
    ano: Optional[int] = None,
    categoria: Optional[str] = None,
    combustivel: Optional[str] = None,
    preco_max: Optional[float] = None,
):
    return [
        c for c in carros.values()
        if (marca is None or c.marca.lower() == marca.lower())
        and (ano is None or c.ano == ano)
        and (categoria is None or c.categoria.lower() == categoria.lower())
        and (combustivel is None or c.combustivel.lower() == combustivel.lower())
        and (preco_max is None or c.preco <= preco_max)
    ]


@app.get("/carros/{carro_id}", response_model=Carro)
def obter(carro_id: int):
    return buscar(carro_id)


@app.post("/carros", response_model=Carro, status_code=201)
def criar(dados: CarroEntrada):
    global proximo_id
    carro = Carro(id=proximo_id, **dados.model_dump())
    carros[carro.id] = carro
    proximo_id += 1
    return carro


@app.put("/carros/{carro_id}", response_model=Carro)
def atualizar(carro_id: int, dados: CarroEntrada):
    buscar(carro_id)
    carros[carro_id] = Carro(id=carro_id, **dados.model_dump())
    return carros[carro_id]


@app.delete("/carros/{carro_id}", status_code=204)
def remover(carro_id: int):
    buscar(carro_id)
    del carros[carro_id]


@app.get("/", include_in_schema=False)
def pagina():
    return FileResponse(Path(__file__).with_name("index.html"))


from fipe import router as fipe_router

app.include_router(fipe_router)
