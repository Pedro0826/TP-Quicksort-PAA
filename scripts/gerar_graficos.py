import csv
import os
import matplotlib.pyplot as plt
import numpy as np

BASE_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CSV_PATH = os.path.join(BASE_DIR, 'resultados.csv')
FIGURAS_DIR = os.path.join(BASE_DIR, 'artigo', 'figuras')
os.makedirs(FIGURAS_DIR, exist_ok=True)

# Configuracao global de estilo para artigos cientificos (SBC / IEEE style)
plt.rcParams.update({
    'font.family': 'serif',
    'font.size': 11,
    'axes.labelsize': 11,
    'axes.titlesize': 12,
    'xtick.labelsize': 10,
    'ytick.labelsize': 10,
    'legend.fontsize': 10,
    'figure.titlesize': 13,
    'lines.linewidth': 1.8,
    'lines.markersize': 6,
    'grid.alpha': 0.4,
    'grid.linestyle': '--'
})

# 1. Grafico de Calibracao de M
def gerar_grafico_calibracao():
    ms = [5, 10, 20, 30, 50]
    tempo_hib = [27.151, 25.738, 25.077, 24.188, 25.916]
    tempo_med3 = [26.721, 26.048, 24.373, 24.001, 25.291]

    plt.figure(figsize=(6, 3.8))
    plt.plot(ms, tempo_hib, 'o-', color='#1f77b4', label='Quicksort Híbrido')
    plt.plot(ms, tempo_med3, 's--', color='#2ca02c', label='Híbrido + Mediana de 3')
    plt.axvline(x=30, color='#d62728', linestyle=':', label='M ótimo adotado (M=30)')
    plt.title('Calibração do Limiar M (Soma dos tempos em n=20k, 100k, 300k)')
    plt.xlabel('Tamanho de corte M (subvetor < M)')
    plt.ylabel('Tempo acumulado (ms)')
    plt.xticks(ms)
    plt.grid(True)
    plt.legend()
    plt.tight_layout()
    plt.savefig(os.path.join(FIGURAS_DIR, 'calibracao_m.pdf'))
    plt.savefig(os.path.join(FIGURAS_DIR, 'calibracao_m.png'), dpi=300)
    plt.close()
    print("Grafico de calibracao gerado.")

# Carregar dados do resultados.csv
def carregar_dados():
    dados = {}
    with open(CSV_PATH, 'r', encoding='utf-8') as f:
        reader = csv.DictReader(f)
        for row in reader:
            perfil = row['perfil']
            n = int(row['n'])
            versao = row['versao']
            t = float(row['tempo_ms'])
            comp = float(row['comparacoes'])
            troca = float(row['trocas'])
            if perfil not in dados:
                dados[perfil] = {}
            if versao not in dados[perfil]:
                dados[perfil][versao] = {'n': [], 'tempo': [], 'comp': [], 'troca': []}
            dados[perfil][versao]['n'].append(n)
            dados[perfil][versao]['tempo'].append(t)
            dados[perfil][versao]['comp'].append(comp)
            dados[perfil][versao]['troca'].append(troca)
    return dados

def gerar_graficos_comparativos(dados):
    estilos = {
        'Tradicional': {'marker': 'o', 'color': '#d62728', 'label': 'Tradicional', 'ls': '-'},
        'Hibrido': {'marker': '^', 'color': '#1f77b4', 'label': 'Híbrido (M=30)', 'ls': '--'},
        'Hibrido+Med3': {'marker': 's', 'color': '#2ca02c', 'label': 'Híbrido + Med3 (M=30)', 'ls': '-.'}
    }

    # 2. Perfil Aleatorio (Tempo)
    plt.figure(figsize=(6, 3.8))
    for v in ['Tradicional', 'Hibrido', 'Hibrido+Med3']:
        plt.plot(dados['Aleatorio'][v]['n'], dados['Aleatorio'][v]['tempo'],
                 marker=estilos[v]['marker'], color=estilos[v]['color'],
                 linestyle=estilos[v]['ls'], label=estilos[v]['label'])
    plt.title('Tempo de Execução - Entrada Aleatória')
    plt.xlabel('Tamanho da Entrada (n)')
    plt.ylabel('Tempo de Execução (ms)')
    plt.grid(True)
    plt.legend()
    plt.tight_layout()
    plt.savefig(os.path.join(FIGURAS_DIR, 'tempo_aleatorio.pdf'))
    plt.savefig(os.path.join(FIGURAS_DIR, 'tempo_aleatorio.png'), dpi=300)
    plt.close()

    # 3. Comparacao de Tempo: Pior Caso vs Mediana de 3 (Escala Semilog / Logaritmica no Y)
    plt.figure(figsize=(6, 3.8))
    for v in ['Tradicional', 'Hibrido', 'Hibrido+Med3']:
        plt.plot(dados['Pior caso'][v]['n'], dados['Pior caso'][v]['tempo'],
                 marker=estilos[v]['marker'], color=estilos[v]['color'],
                 linestyle=estilos[v]['ls'], label=estilos[v]['label'])
    plt.yscale('log')
    plt.title('Tempo de Execução - Pior Caso (Escala Logarítmica)')
    plt.xlabel('Tamanho da Entrada (n)')
    plt.ylabel('Tempo de Execução (ms) [Log]')
    plt.grid(True, which="both", ls="--")
    plt.legend()
    plt.tight_layout()
    plt.savefig(os.path.join(FIGURAS_DIR, 'tempo_pior_caso.pdf'))
    plt.savefig(os.path.join(FIGURAS_DIR, 'tempo_pior_caso.png'), dpi=300)
    plt.close()

    # 4. Comparacao de Tempo: Inverso e Repetidos
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(10, 4))
    for v in ['Tradicional', 'Hibrido', 'Hibrido+Med3']:
        ax1.plot(dados['Inverso'][v]['n'], dados['Inverso'][v]['tempo'],
                 marker=estilos[v]['marker'], color=estilos[v]['color'],
                 linestyle=estilos[v]['ls'], label=estilos[v]['label'])
    ax1.set_yscale('log')
    ax1.set_title('Entrada Inversa (Log)')
    ax1.set_xlabel('Tamanho n')
    ax1.set_ylabel('Tempo (ms)')
    ax1.grid(True, which="both", ls="--")
    ax1.legend()

    for v in ['Tradicional', 'Hibrido', 'Hibrido+Med3']:
        ax2.plot(dados['Repetidos'][v]['n'], dados['Repetidos'][v]['tempo'],
                 marker=estilos[v]['marker'], color=estilos[v]['color'],
                 linestyle=estilos[v]['ls'], label=estilos[v]['label'])
    ax2.set_title('Entrada com Repetidos')
    ax2.set_xlabel('Tamanho n')
    ax2.set_ylabel('Tempo (ms)')
    ax2.grid(True)
    ax2.legend()
    plt.tight_layout()
    plt.savefig(os.path.join(FIGURAS_DIR, 'tempo_inverso_repetidos.pdf'))
    plt.savefig(os.path.join(FIGURAS_DIR, 'tempo_inverso_repetidos.png'), dpi=300)
    plt.close()

    # 5. Operacoes (Comparações e Trocas) para Aleatorio n=50000
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(10, 3.8))
    versoes = ['Tradicional', 'Hibrido', 'Hibrido+Med3']
    labels = ['Tradicional', 'Híbrido', 'Híb.+Med3']
    cores = ['#d62728', '#1f77b4', '#2ca02c']

    comps_50k = [dados['Aleatorio'][v]['comp'][3] for v in versoes]
    trocas_50k = [dados['Aleatorio'][v]['troca'][3] for v in versoes]

    ax1.bar(labels, comps_50k, color=cores, width=0.55)
    ax1.set_title('Comparações (Aleatório, n=50.000)')
    ax1.set_ylabel('Contagem de Comparações')
    ax1.grid(axis='y', linestyle='--')
    for i, val in enumerate(comps_50k):
        ax1.text(i, val * 1.02, f'{int(val):,}', ha='center', fontsize=9)
    ax1.set_ylim(0, max(comps_50k) * 1.15)

    ax2.bar(labels, trocas_50k, color=cores, width=0.55)
    ax2.set_title('Trocas/Movimentações (Aleatório, n=50.000)')
    ax2.set_ylabel('Contagem de Trocas e Movimentações')
    ax2.grid(axis='y', linestyle='--')
    for i, val in enumerate(trocas_50k):
        ax2.text(i, val * 1.02, f'{int(val):,}', ha='center', fontsize=9)
    ax2.set_ylim(0, max(trocas_50k) * 1.15)

    plt.tight_layout()
    plt.savefig(os.path.join(FIGURAS_DIR, 'operacoes_aleatorio.pdf'))
    plt.savefig(os.path.join(FIGURAS_DIR, 'operacoes_aleatorio.png'), dpi=300)
    plt.close()
    print("Graficos comparativos gerados com sucesso em artigo/figuras/.")

if __name__ == '__main__':
    gerar_grafico_calibracao()
    d = carregar_dados()
    gerar_graficos_comparativos(d)
