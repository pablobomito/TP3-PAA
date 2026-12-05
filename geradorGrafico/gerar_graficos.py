import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv("resultados_benchmark.csv")
tam_padrao = df["tamanho_padrao"].iloc[0]

plt.figure(figsize=(9, 5.5))
plt.plot(
    df["tamanho_texto"] / 1e6,
    df["tempo_bmh_ms"],
    marker="o",
    linewidth=2,
    label="Boyer-Moore-Horspool (BMH)",
)
plt.plot(
    df["tamanho_texto"] / 1e6,
    df["tempo_alg2_ms"],
    marker="s",
    linewidth=2,
    linestyle="--",
    label="Força Bruta (Algoritmo 2)",
)

plt.title(f"Comparação de Tempo de Execução — Casamento Exato (Padrão m = {tam_padrao} caracteres)")
plt.xlabel("Tamanho do Texto n (milhões de caracteres)")
plt.ylabel("Tempo Médio de Busca (ms)")
plt.grid(True, linestyle=":", alpha=0.7)
plt.legend()
plt.tight_layout()

plt.savefig("grafico_comparacao.png", dpi=300)
print("Gráfico salvo em 'grafico_comparacao.png'.")