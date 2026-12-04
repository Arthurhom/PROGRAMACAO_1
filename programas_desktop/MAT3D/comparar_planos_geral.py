"""
Comparador geral de planos tangentes, gradientes e versores.

Aceita qualquer função de DUAS variáveis que o SymPy consiga interpretar.

Exemplo:
    python comparar_planos_geral.py \
      --func "t*exp(s*t)" \
      --vars s t \
      --points "0 2" "0 4" \
      --save comparacao.png

Outro exemplo:
    python comparar_planos_geral.py \
      --func "x**2 + 3*x*y - sin(y)" \
      --vars x y \
      --points "1 0" "-1 2"

Também aceita --interactive para solicitar os dados pelo terminal.
"""

from __future__ import annotations

import argparse
import sys
from typing import Sequence

import matplotlib.pyplot as plt
import numpy as np
import sympy as sp



def parse_expression(text: str, names: Sequence[str]):
    """Interpretar uma expressão matemática com nomes e funções permitidos."""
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
        raise ValueError(f"Variável(is) não declarada(s) em --vars: {unknown}")
    return expression, [symbols[name] for name in names]


def parse_numbers(values: Sequence[str], label: str) -> np.ndarray:
    try:
        return np.array([float(value.replace(",", ".")) for value in values], dtype=float)
    except ValueError as exc:
        raise ValueError(f"Valores inválidos para {label}: {values}") from exc


def format_number(value, digits=6):
    try:
        numeric = float(value)
        if abs(numeric - round(numeric)) < 1e-10:
            return str(int(round(numeric)))
        return f"{numeric:.{digits}g}"
    except (TypeError, ValueError):
        return str(value)


def format_vector(values, digits=6):
    return "(" + ", ".join(format_number(value, digits) for value in values) + ")"


def format_expression(expr):
    return sp.sstr(sp.simplify(expr))


def calculate_at_point(expression, symbols, point):
    substitutions = dict(zip(symbols, point))
    partials = [sp.diff(expression, symbol) for symbol in symbols]
    exact_gradient = [sp.simplify(partial.subs(substitutions)) for partial in partials]
    try:
        gradient = np.array([float(value.evalf()) for value in exact_gradient], dtype=float)
        function_value = float(expression.subs(substitutions).evalf())
    except (TypeError, ValueError, sp.SympifyError) as exc:
        raise ValueError(f"Não foi possível avaliar a função no ponto {point}: {exc}") from exc

    norm = float(np.linalg.norm(gradient))
    versor = gradient / norm if norm > 1e-12 else None
    return {
        "substitutions": substitutions,
        "partials": partials,
        "exact_gradient": exact_gradient,
        "gradient": gradient,
        "function_value": function_value,
        "norm": norm,
        "versor": versor,
    }


def tangent_expression(expression, symbols, point, result):
    s, t = symbols
    a, b = point
    z0 = sp.N(expression.subs(result["substitutions"]))
    ds, dt = result["exact_gradient"]
    # Forma geral do plano e forma expandida, ambas úteis para estudo.
    general = z0 + ds * (s - a) + dt * (t - b)
    return sp.simplify(general), sp.expand(general)


def gradient_descent_paths(expression, symbols, points, learning_rate, steps):
    """Calcular x_(k+1) = x_k - eta*grad f(x_k) para cada ponto."""
    gradient_expr = [sp.diff(expression, symbol) for symbol in symbols]
    gradient_fn = sp.lambdify(tuple(symbols), gradient_expr, modules=["numpy"])
    paths = []
    for start in points:
        current = np.array(start, dtype=float)
        path = [current.copy()]
        for _ in range(steps):
            try:
                raw_gradient = np.asarray(gradient_fn(*current), dtype=float).reshape(-1)
            except (TypeError, ValueError, FloatingPointError):
                break
            if raw_gradient.size != 2 or not np.all(np.isfinite(raw_gradient)):
                break
            # Evita que uma função muito íngreme faça o caminho explodir.
            grad_norm = np.linalg.norm(raw_gradient)
            step = learning_rate * raw_gradient
            if grad_norm > 40:
                step *= 40 / grad_norm
            next_point = current - step
            if not np.all(np.isfinite(next_point)) or np.linalg.norm(next_point) > 1e4:
                break
            path.append(next_point.copy())
            current = next_point
        paths.append(np.array(path))
    return paths


def print_results(expression, symbols, points, results, tangent_planes, paths):
    print("\n" + "=" * 78)
    print("COMPARADOR GERAL DE PLANOS TANGENTES")
    print("=" * 78)
    print(f"Função: f({', '.join(map(str, symbols))}) = {format_expression(expression)}")
    print("\nDerivadas parciais:")
    for symbol, partial in zip(symbols, results[0]["partials"]):
        print(f"  ∂f/∂{symbol} = {format_expression(partial)}")

    for index, (point, result, plane) in enumerate(zip(points, results, tangent_planes), start=1):
        label = "A" if index == 1 else "B"
        print(f"\nPonto {label} = {format_vector(point)}")
        print(f"  f({label}) = {format_number(result['function_value'])}")
        print(f"  gradiente ∇f({label}) = {format_vector(result['gradient'])}")
        print(f"  ||∇f({label})|| = {format_number(result['norm'])}")
        if result["versor"] is None:
            print("  versor do gradiente: indefinido (gradiente nulo)")
        else:
            print(f"  versor do gradiente = {format_vector(result['versor'])}")
        print(f"  plano tangente (geral): z = {format_expression(plane[0])}")
        print(f"  plano tangente (expandido): z = {format_expression(plane[1])}")
        final_point = paths[index - 1][-1]
        final_value = float(expression.subs(dict(zip(symbols, final_point))).evalf())
        print(f"  descida do gradiente: {len(paths[index - 1]) - 1} passos")
        print(f"  ponto final aproximado: {format_vector(final_point)}")
        print(f"  f(ponto final) = {format_number(final_value)}")
    print("=" * 78)


def project(s, t, z):
    # Projeção isométrica simples para desenhar a superfície em Matplotlib.
    return np.array([430 + s * 410 + (t - 2.5) * 28,
                     450 + s * 85 - (t - 0.5) * 26 - z * 14])


def plot_comparison(expression, symbols, points, results, tangent_planes, paths, output_path=None):
    s_symbol, t_symbol = symbols

    fig = plt.figure(figsize=(15, 11), constrained_layout=True)
    fig.suptitle(
        f"Planos tangentes, curvas de nível e descida do gradiente — f({s_symbol},{t_symbol}) = {format_expression(expression)}",
        fontsize=15,
    )
    layout = fig.add_gridspec(2, 2, height_ratios=[1.05, 0.95], hspace=0.28, wspace=0.12)

    colors = ["#e85d54", "#168aad"]
    plane_colors = ["#ffb4a2", "#90e0ef"]
    labels = ["A", "B"]

    for index, (point, result, plane) in enumerate(zip(points, results, tangent_planes)):
        ax = fig.add_subplot(layout[0, index], projection="3d")
        a, b = point
        s_span = max(0.22, abs(a) * 0.32 + 0.18)
        t_span = max(0.7, abs(b) * 0.28 + 0.55)
        s_values = np.linspace(a - s_span, a + s_span, 38)
        t_values = np.linspace(b - t_span, b + t_span, 38)
        S, T = np.meshgrid(s_values, t_values)

        tangent_fn = sp.lambdify((s_symbol, t_symbol), plane[0], modules=["numpy"])
        with np.errstate(all="ignore"):
            Z = np.asarray(tangent_fn(S, T), dtype=float)
        Z = np.where(np.isfinite(Z), Z, np.nan)
        ax.plot_surface(S, T, Z, color=plane_colors[index], alpha=0.7, linewidth=0)

        z0 = result["function_value"]
        ax.scatter([a], [b], [z0], color=colors[index], s=60, depthshade=False, label=f"{labels[index]} = {format_vector(point)}")

        g = result["gradient"]
        # A seta é reduzida na tela para não sair do painel; os valores reais estão na legenda.
        grad_scale = max(0.15, min(0.42, 0.32 / max(1.0, np.linalg.norm(g))))
        ax.quiver(a, b, z0, g[0] * grad_scale, g[1] * grad_scale, 0,
                  color=colors[index], linewidth=3, arrow_length_ratio=0.18,
                  label=f"∇f = {format_vector(g)}")
        if result["versor"] is not None:
            u = result["versor"]
            ax.quiver(a, b, z0 + 0.03, u[0] * 0.65, u[1] * 0.65, 0,
                      color="#f4a261", linewidth=2.5, arrow_length_ratio=0.18,
                      label=f"versor = {format_vector(u, 3)}")

        ax.text(a, b, z0 + 0.12, f"{labels[index]}: f={format_number(z0)}", fontsize=9)
        ax.set_xlabel(str(s_symbol))
        ax.set_ylabel(str(t_symbol))
        ax.set_zlabel("z")
        ax.set_title(f"Ponto {labels[index]} = {format_vector(point)}\nPlano: z = {format_expression(plane[1])}")
        ax.legend(loc="upper left", fontsize=8)
        ax.view_init(elev=26, azim=-58)

    # Painel inferior: mapa das curvas de nível e caminho x_(k+1)=x_k-eta*grad f(x_k).
    ax_contour = fig.add_subplot(layout[1, :])
    s0 = min(point[0] for point in points)
    s1 = max(point[0] for point in points)
    t0 = min(point[1] for point in points)
    t1 = max(point[1] for point in points)
    s_margin = max(0.4, (s1 - s0) * 0.55 + 0.25)
    t_margin = max(1.0, (t1 - t0) * 0.45 + 0.55)
    s_values = np.linspace(s0 - s_margin, s1 + s_margin, 180)
    t_values = np.linspace(t0 - t_margin, t1 + t_margin, 180)
    S, T = np.meshgrid(s_values, t_values)
    evaluator = sp.lambdify((s_symbol, t_symbol), expression, modules=["numpy"])
    with np.errstate(all="ignore"):
        Z = np.asarray(evaluator(S, T), dtype=float)
    Z = np.where(np.isfinite(Z), Z, np.nan)
    finite = Z[np.isfinite(Z)]
    if finite.size == 0:
        raise ValueError("Não há valores finitos para desenhar as curvas de nível na região escolhida.")
    low, high = np.nanpercentile(finite, [3, 97])
    if np.isclose(low, high):
        low, high = low - 1, high + 1
    Z_display = np.clip(Z, low, high)
    filled = ax_contour.contourf(S, T, Z_display, levels=20, cmap="GnBu", alpha=0.8)
    levels = np.linspace(low, high, 12)
    contour = ax_contour.contour(S, T, Z_display, levels=levels, colors="#315a63", linewidths=0.75, alpha=0.65)
    ax_contour.clabel(contour, inline=True, fontsize=7, fmt="%.2g")
    for index, (point, path) in enumerate(zip(points, paths)):
        color = colors[index]
        label = labels[index]
        values = []
        for s_value, t_value in path:
            try:
                values.append(float(expression.subs({s_symbol: s_value, t_symbol: t_value}).evalf()))
            except (TypeError, ValueError):
                values.append(np.nan)
        values = np.asarray(values)
        ax_contour.plot(path[:, 0], path[:, 1], color=color, linewidth=2.6, marker="o", markersize=3.5, label=f"descida a partir de {label}")
        ax_contour.scatter([point[0]], [point[1]], color=color, s=70, edgecolor="white", linewidth=1.5, zorder=5, label=f"início {label}: f={format_number(values[0])}")
        ax_contour.scatter([path[-1, 0]], [path[-1, 1]], color=color, marker="X", s=72, edgecolor="white", linewidth=1.2, zorder=5)
        # Curva de nível que passa pelo ponto inicial, destacada de forma pontilhada.
        start_level = values[0]
        if low <= start_level <= high:
            ax_contour.contour(S, T, Z_display, levels=[start_level], colors=[color], linestyles="--", linewidths=1.4, alpha=0.9)
    ax_contour.set_xlabel(str(s_symbol))
    ax_contour.set_ylabel(str(t_symbol))
    ax_contour.set_title("Mapa de curvas de nível e caminhos de descida do gradiente")
    ax_contour.grid(alpha=0.18)
    ax_contour.legend(loc="upper right", fontsize=8, ncol=2)
    fig.colorbar(filled, ax=ax_contour, shrink=0.86, pad=0.02, label="f(s,t)")

    fig.text(0.5, 0.015, "Nas curvas de nível, cada caminho segue na direção −∇f e tende a diminuir o valor de f. A escala das setas nos planos é visual.", ha="center", fontsize=9)
    # O layout é gerenciado por constrained_layout para acomodar os dois eixos 3D e a colorbar.
    if output_path:
        fig.savefig(output_path, dpi=180, bbox_inches="tight")
        print(f"Gráfico salvo em: {output_path}")
    else:
        print("Dica: arraste nos painéis para girar os gráficos.")
        plt.show()


def interactive_input():
    print("Comparador geral de planos tangentes")
    function = input("Função (ex.: t*exp(s*t)): ").strip()
    names = input("Duas variáveis separadas por espaço (ex.: s t): ").split()
    point_a = input("Ponto A, com duas coordenadas (ex.: 0 2): ").split()
    point_b = input("Ponto B, com duas coordenadas (ex.: 0 4): ").split()
    return function, names, point_a, point_b


def main():
    parser = argparse.ArgumentParser(description="Comparar planos tangentes de uma função geral de duas variáveis.")
    parser.add_argument("--func", help="Função, por exemplo: 't*exp(s*t)'.")
    parser.add_argument("--vars", nargs=2, help="Duas variáveis, por exemplo: s t.")
    parser.add_argument("--points", nargs=2, metavar=("A", "B"), help="Dois pontos como textos: --points '0 2' '0 4'.")
    parser.add_argument("--point-a", nargs=2, metavar=("s", "t"), help="Coordenadas do primeiro ponto.")
    parser.add_argument("--point-b", nargs=2, metavar=("s", "t"), help="Coordenadas do segundo ponto.")
    parser.add_argument("--learning-rate", type=float, default=0.025, help="Passo da descida do gradiente (padrão: 0.025).")
    parser.add_argument("--steps", type=int, default=28, help="Quantidade de passos da descida do gradiente (padrão: 28).")
    parser.add_argument("--save", help="Salvar a figura em PNG.")
    parser.add_argument("--interactive", action="store_true", help="Solicitar os dados pelo terminal.")
    args = parser.parse_args()

    try:
        if args.interactive or not (args.func and args.vars and ((args.point_a and args.point_b) or args.points)):
            function, names, point_a_values, point_b_values = interactive_input()
        else:
            function, names = args.func, args.vars
            if args.points:
                point_a_values, point_b_values = args.points[0].split(), args.points[1].split()
            else:
                point_a_values, point_b_values = args.point_a, args.point_b

        if len(names) != 2:
            raise ValueError("Esta visualização compara planos tangentes de funções com exatamente duas variáveis.")
        expression, symbols = parse_expression(function, names)
        point_a = parse_numbers(point_a_values, "ponto A")
        point_b = parse_numbers(point_b_values, "ponto B")
        if args.learning_rate <= 0:
            raise ValueError("--learning-rate precisa ser positivo.")
        if args.steps < 1:
            raise ValueError("--steps precisa ser pelo menos 1.")
        points = [point_a, point_b]
        results = [calculate_at_point(expression, symbols, point) for point in points]
        tangent_planes = [tangent_expression(expression, symbols, point, result) for point, result in zip(points, results)]
        paths = gradient_descent_paths(expression, symbols, points, args.learning_rate, args.steps)
        print_results(expression, symbols, points, results, tangent_planes, paths)
        plot_comparison(expression, symbols, points, results, tangent_planes, paths, args.save)
    except (ValueError, TypeError, sp.SympifyError) as exc:
        print(f"Erro: {exc}", file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
