"""
Calculadora geral de cálculo multivariável.

Exemplos:
  python derivadas_multivariaveis.py --func "4*y*sqrt(x)" --vars x y --point 4 1 --vector 1 8
  python derivadas_multivariaveis.py --func "ln(3*r+6*s+9*t)" --vars r s t --point 1 1 1 --vector 4 12 6
  python derivadas_multivariaveis.py --interactive

A ferramenta calcula todas as derivadas parciais, o gradiente no ponto,
o versor da direção informada, a derivada direcional e a taxa máxima.
Para duas variáveis, desenha a superfície z=f(x,y). Para três variáveis,
desenha o ponto, o gradiente, o versor e o plano tangente associado à função.
"""

from __future__ import annotations

import argparse
import sys
from typing import Sequence

import matplotlib.pyplot as plt
import numpy as np
import sympy as sp



def parse_expression(text: str, names: Sequence[str]):
    """Interpretar uma expressão matemática com funções comuns."""
    symbols = {name: sp.Symbol(name, real=True) for name in names}
    allowed = {
        **symbols,
        "sqrt": sp.sqrt,
        "ln": sp.log,
        "log": sp.log,
        "sin": sp.sin,
        "cos": sp.cos,
        "tan": sp.tan,
        "exp": sp.exp,
        "abs": sp.Abs,
        "pi": sp.pi,
        "e": sp.E,
    }
    try:
        expression = sp.sympify(text.replace("^", "**"), locals=allowed)
    except Exception as exc:
        raise ValueError(f"Não foi possível interpretar a função: {exc}") from exc
    unknown = expression.free_symbols - set(symbols.values())
    if unknown:
        raise ValueError(f"Variável(is) não declarada(s) na lista --vars: {unknown}")
    return expression, [symbols[name] for name in names]


def numbers(values: Sequence[str], label: str) -> np.ndarray:
    try:
        result = np.array([float(value.replace(",", ".")) for value in values], dtype=float)
    except ValueError as exc:
        raise ValueError(f"Valores inválidos para {label}: {values}") from exc
    return result


def format_vector(vector: Sequence[float]) -> str:
    return "(" + ", ".join(f"{value:.8g}" for value in vector) + ")"


def calculate(expression, symbols, point: np.ndarray, direction: np.ndarray | None):
    partials = [sp.diff(expression, symbol) for symbol in symbols]
    substitutions = dict(zip(symbols, point))
    gradient_exact = [sp.simplify(partial.subs(substitutions)) for partial in partials]
    try:
        gradient = np.array([float(value.evalf()) for value in gradient_exact], dtype=float)
    except (TypeError, ValueError) as exc:
        raise ValueError("O gradiente não pôde ser avaliado numericamente no ponto.") from exc

    function_at_point = sp.simplify(expression.subs(substitutions))
    gradient_norm = float(np.linalg.norm(gradient))
    max_direction = gradient / gradient_norm if gradient_norm else None

    versor = None
    directional = None
    if direction is not None:
        direction_norm = float(np.linalg.norm(direction))
        if direction_norm == 0:
            raise ValueError("O vetor de direção não pode ser nulo.")
        versor = direction / direction_norm
        directional = float(gradient @ versor)

    return {
        "partials": partials,
        "function_at_point": function_at_point,
        "gradient_exact": gradient_exact,
        "gradient": gradient,
        "gradient_norm": gradient_norm,
        "max_direction": max_direction,
        "versor": versor,
        "directional": directional,
    }


def print_results(expression, symbols, point, direction, result):
    names = ", ".join(str(symbol) for symbol in symbols)
    print("\n" + "=" * 72)
    print("CÁLCULO MULTIVARIÁVEL")
    print("=" * 72)
    print(f"Função: f({names}) = {sp.sstr(expression)}")
    print(f"Ponto:  A = {format_vector(point)}")
    if direction is not None:
        print(f"Vetor de direção: v = {format_vector(direction)}")
    print("\nDerivadas parciais:")
    for symbol, partial in zip(symbols, result["partials"]):
        print(f"  ∂f/∂{symbol} = {sp.sstr(partial)}")
    print("\nNo ponto A:")
    print(f"  f(A) = {sp.sstr(result['function_at_point'])}")
    print(f"  ∇f(A) = {format_vector(result['gradient'])}")
    print(f"  ||∇f(A)|| = {result['gradient_norm']:.8g}")
    if result["max_direction"] is not None:
        print(f"  Versor da taxa máxima = {format_vector(result['max_direction'])}")
    else:
        print("  Gradiente nulo: a taxa máxima é 0 e toda direção unitária é possível.")
    if result["versor"] is not None:
        print(f"  Versor de v = {format_vector(result['versor'])}")
        print(f"  D_v f(A) = ∇f(A) · versor = {result['directional']:.8g}")
    print("=" * 72)


def ranges_for_point(point: np.ndarray):
    center = point[:2]
    span = max(3.0, float(np.max(np.abs(center)) * 0.65 + 2.0))
    return np.linspace(center[0] - span, center[0] + span, 90), np.linspace(center[1] - span, center[1] + span, 90)


def plot_two_variables(expression, symbols, point, result, output_path=None):
    x_symbol, y_symbol = symbols
    x_values, y_values = ranges_for_point(point)
    X, Y = np.meshgrid(x_values, y_values)
    evaluator = sp.lambdify((x_symbol, y_symbol), expression, modules=["numpy"])
    with np.errstate(all="ignore"):
        Z = np.asarray(evaluator(X, Y), dtype=float)
    Z = np.where(np.isfinite(Z), Z, np.nan)
    finite = Z[np.isfinite(Z)]
    if finite.size == 0:
        raise ValueError("Não há valores reais finitos na região escolhida para o gráfico.")
    low, high = np.nanpercentile(finite, [2, 98])
    Z_display = np.clip(Z, low, high)

    fig = plt.figure(figsize=(11, 8))
    ax = fig.add_subplot(111, projection="3d")
    ax.plot_surface(X, Y, Z_display, cmap="viridis", alpha=0.78, linewidth=0, antialiased=True)
    point_z = float(sp.N(expression.subs(dict(zip(symbols, point)))))
    ax.scatter(*point, point_z, color="black", s=55, label=f"A={format_vector(point)}")

    # O gradiente e o versor são vetores no plano das variáveis; desenhá-los a partir de A.
    grad = result["gradient"]
    scale = max(1.0, span := (x_values[-1] - x_values[0]) * 0.10) / max(1.0, np.linalg.norm(grad))
    ax.quiver(point[0], point[1], point_z, grad[0] * scale, grad[1] * scale, 0,
              color="crimson", linewidth=3, arrow_length_ratio=0.18, label="gradiente")
    if result["versor"] is not None:
        ax.quiver(point[0], point[1], point_z, result["versor"][0], result["versor"][1], 0,
                  color="darkorange", linewidth=3, arrow_length_ratio=0.18, label="versor de v")

    ax.set_xlabel(str(x_symbol))
    ax.set_ylabel(str(y_symbol))
    ax.set_zlabel("f")
    ax.set_title("Superfície da função e vetores no ponto A")
    ax.legend(loc="upper left")
    fig.tight_layout()
    save_or_show(fig, output_path)


def plot_three_variables(expression, symbols, point, result, output_path=None):
    # Para uma função de três variáveis, o gráfico de f teria quatro dimensões.
    # O plano tangente é a visualização local correta para o gradiente.
    fig = plt.figure(figsize=(11, 8))
    ax = fig.add_subplot(111, projection="3d")
    r = max(3.0, float(np.max(np.abs(point)) * 0.6 + 2.0))
    a = np.linspace(point[0] - r, point[0] + r, 20)
    b = np.linspace(point[1] - r, point[1] + r, 20)
    A, B = np.meshgrid(a, b)
    c0 = point[2]
    g = result["gradient"]
    if abs(g[2]) > 1e-12:
        C = c0 - (g[0] * (A - point[0]) + g[1] * (B - point[1])) / g[2]
        ax.plot_surface(A, B, C, alpha=0.32, color="mediumpurple", linewidth=0,
                        label="plano tangente")
    else:
        # Caso raro: plano tangente paralelo ao eixo z.
        C = np.full_like(A, c0)
        ax.plot_surface(A, B, C, alpha=0.32, color="mediumpurple", linewidth=0)

    ax.scatter(*point, color="black", s=60, label=f"A={format_vector(point)}")
    grad_scale = max(1.0, r * 0.55) / max(1.0, np.linalg.norm(g))
    ax.quiver(*point, *(g * grad_scale), color="crimson", linewidth=3,
              arrow_length_ratio=0.15, label="gradiente")
    if result["versor"] is not None:
        ax.quiver(*point, *(result["versor"] * r * 0.55), color="darkorange", linewidth=3,
                  arrow_length_ratio=0.15, label="versor de v")
    ax.set_xlabel(str(symbols[0]))
    ax.set_ylabel(str(symbols[1]))
    ax.set_zlabel(str(symbols[2]))
    ax.set_title("Plano tangente local, gradiente e versor\n(f de três variáveis não cabe em um gráfico 3D comum)")
    ax.legend(loc="upper left")
    fig.tight_layout()
    save_or_show(fig, output_path)


def save_or_show(fig, output_path):
    if output_path:
        fig.savefig(output_path, dpi=180, bbox_inches="tight")
        print(f"Gráfico salvo em: {output_path}")
    else:
        print("Dica: clique e arraste no gráfico para girá-lo.")
        plt.show()


def interactive_args():
    print("Calculadora de derivadas multivariáveis")
    function = input("Função (ex.: 4*y*sqrt(x)): ").strip()
    variables = input("Variáveis separadas por espaço (ex.: x y): ").split()
    point = input(f"Ponto A com {len(variables)} coordenadas: ").split()
    vector = input("Vetor de direção (Enter para omitir): ").split()
    return function, variables, point, vector or None


def main():
    parser = argparse.ArgumentParser(description="Derivadas, gradiente, versor e gráficos.")
    parser.add_argument("--func", help="Expressão da função, por exemplo '4*y*sqrt(x)'.")
    parser.add_argument("--vars", nargs="+", help="Variáveis, por exemplo x y ou r s t.")
    parser.add_argument("--point", nargs="+", help="Coordenadas do ponto A.")
    parser.add_argument("--vector", nargs="+", help="Vetor de direção; opcional.")
    parser.add_argument("--save", help="Caminho para salvar o gráfico PNG; sem isso, abre uma janela.")
    parser.add_argument("--interactive", action="store_true", help="Solicitar os dados pelo terminal.")
    args = parser.parse_args()

    try:
        if args.interactive or not all([args.func, args.vars, args.point]):
            function, variables, point_values, vector_values = interactive_args()
        else:
            function, variables, point_values, vector_values = args.func, args.vars, args.point, args.vector
        if len(variables) not in (2, 3):
            raise ValueError("A visualização suporta exatamente 2 ou 3 variáveis.")
        if len(point_values) != len(variables):
            raise ValueError("O ponto precisa ter a mesma quantidade de coordenadas das variáveis.")
        if vector_values is not None and len(vector_values) != len(variables):
            raise ValueError("O vetor precisa ter a mesma quantidade de componentes das variáveis.")
        expression, symbols = parse_expression(function, variables)
        point = numbers(point_values, "ponto")
        direction = numbers(vector_values, "vetor") if vector_values is not None else None
        result = calculate(expression, symbols, point, direction)
        print_results(expression, symbols, point, direction, result)
        if len(symbols) == 2:
            plot_two_variables(expression, symbols, point, result, args.save)
        else:
            plot_three_variables(expression, symbols, point, result, args.save)
    except (ValueError, TypeError, sp.SympifyError) as exc:
        print(f"Erro: {exc}", file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
