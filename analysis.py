import pandas as pd
import matplotlib.pyplot as plt
import os
import numpy as np

def create_comparative_bar_charts(metrics_path, output_path):
    """Создать сравнительные столбчатые диаграммы для всех метрик"""
    
    # Загружаем данные
    df = pd.read_csv(metrics_path)
    
    # Создаем папку для графиков если её нет
    os.makedirs(output_path, exist_ok=True)
    
    # Метрики для сравнения
    metrics_to_plot = [
        'HitRate', 'MissRate', 'AverageAccessTime', 'OperationsPerSecond',
        'MemoryEfficiency', 'OverheadPercentage', 'StabilityScore',
        'CoefficientOfVariation', 'OverallEfficiency', 'CostEffectiveness',
        'CostPerOperation', 'WarmupTime', 'WarmupStabilizationTime'
    ]
    
    # Цвета для разных алгоритмов
    colors = {
        'LRU_Iterative': '#1f77b4',
        'LRU_Recursive': '#aec7e8', 
        'LFU_Iterative': '#ff7f0e',
        'LFU_Recursive': '#ffbb78'
    }
    
    for metric in metrics_to_plot:
        if metric in df.columns:
            plt.figure(figsize=(12, 8))
            
            # Подготовка данных
            algorithms = df['Algorithm'].unique()
            x_pos = np.arange(len(algorithms))
            values = [df[df['Algorithm'] == alg][metric].values[0] for alg in algorithms]
            
            # Создание столбцов с соответствующими цветами
            bars = plt.bar(x_pos, values, color=[colors.get(alg, 'gray') for alg in algorithms], 
                          alpha=0.7, edgecolor='black', linewidth=1)
            
            # Настройка графика
            plt.title(f'Сравнение {metric}\n(Размер кэша: {os.path.basename(os.path.dirname(metrics_path))})', 
                     fontsize=14, fontweight='bold', pad=20)
            plt.xlabel('Алгоритм и подход', fontsize=12)
            plt.ylabel(metric, fontsize=12)
            plt.xticks(x_pos, [alg.replace('_', ' ').replace('Iterative', 'Итер.').replace('Recursive', 'Рекур.') 
                              for alg in algorithms], rotation=45)
            
            # Добавление значений на столбцы
            for bar, value in zip(bars, values):
                plt.text(bar.get_x() + bar.get_width()/2, bar.get_height() + max(values)*0.01,
                        f'{value:.2f}', ha='center', va='bottom', fontsize=10)
            
            # Добавление легенды
            from matplotlib.patches import Patch
            legend_elements = [
                Patch(facecolor=colors['LRU_Iterative'], label='LRU Итеративный'),
                Patch(facecolor=colors['LRU_Recursive'], label='LRU Рекурсивный'),
                Patch(facecolor=colors['LFU_Iterative'], label='LFU Итеративный'),
                Patch(facecolor=colors['LFU_Recursive'], label='LFU Рекурсивный')
            ]
            plt.legend(handles=legend_elements, loc='upper right')
            
            plt.grid(axis='y', alpha=0.3)
            plt.tight_layout()
            
            # Сохранение графика
            filename = f"{metric}_comparison.png"
            plt.savefig(os.path.join(output_path, filename), dpi=300, bbox_inches='tight')
            plt.close()
            
            print(f"Создан график: {filename}")

def create_combined_analysis():
    """Создать комбинированный анализ по всем размерам кэша"""
    
    base_path = "analysis"
    sizes = [50, 100, 1000, 1500]
    
    # Создаем общую папку для всех графиков
    overall_output = "analysis/combined_charts"
    os.makedirs(overall_output, exist_ok=True)
    
    for size in sizes:
        metrics_path = os.path.join(base_path, f"size_{size}", "metrics.csv")
        output_path = os.path.join(base_path, f"size_{size}", "charts")
        
        if os.path.exists(metrics_path):
            print(f"\n{'='*60}")
            print(f"ОБРАБОТКА РАЗМЕРА КЭША: {size}")
            print(f"{'='*60}")
            
            create_comparative_bar_charts(metrics_path, output_path)
            
            # Также создаем графики в общей папке с указанием размера
            size_output_path = os.path.join(overall_output, f"size_{size}")
            create_comparative_bar_charts(metrics_path, size_output_path)

def create_scaling_analysis():
    """Анализ масштабируемости по размерам кэша"""
    
    base_path = "analysis"
    sizes = [50, 100, 1000, 1500]
    
    # Собираем данные по всем размерам
    scaling_data = {}
    
    for size in sizes:
        metrics_path = os.path.join(base_path, f"size_{size}", "metrics.csv")
        if os.path.exists(metrics_path):
            df = pd.read_csv(metrics_path)
            scaling_data[size] = df
    
    # Ключевые метрики для анализа масштабируемости
    key_metrics = ['AverageAccessTime', 'OperationsPerSecond', 'HitRate', 'MemoryEfficiency']
    
    for metric in key_metrics:
        plt.figure(figsize=(14, 8))
        
        for algorithm in ['LRU_Iterative', 'LRU_Recursive', 'LFU_Iterative', 'LFU_Recursive']:
            values = []
            valid_sizes = []
            
            for size in sizes:
                if size in scaling_data:
                    df_size = scaling_data[size]
                    algorithm_data = df_size[df_size['Algorithm'] == algorithm]
                    if not algorithm_data.empty and metric in algorithm_data.columns:
                        values.append(algorithm_data[metric].values[0])
                        valid_sizes.append(size)
            
            if values:
                plt.plot(valid_sizes, values, marker='o', linewidth=2, markersize=8, 
                        label=algorithm.replace('_', ' ').replace('Iterative', 'Итер.').replace('Recursive', 'Рекур.'))
        
        plt.title(f'Масштабируемость: {metric}', fontsize=16, fontweight='bold')
        plt.xlabel('Размер кэша', fontsize=12)
        plt.ylabel(metric, fontsize=12)
        plt.xscale('log')
        plt.grid(True, alpha=0.3)
        plt.legend()
        plt.tight_layout()
        
        # Сохранение
        output_path = "analysis/combined_charts"
        os.makedirs(output_path, exist_ok=True)
        plt.savefig(os.path.join(output_path, f"scaling_{metric}.png"), dpi=300, bbox_inches='tight')
        plt.close()
        
        print(f"Создан график масштабируемости: scaling_{metric}.png")

if __name__ == "__main__":
    # Создаем диаграммы для каждого размера кэша
    create_combined_analysis()
    
    # Создаем анализ масштабируемости
    create_scaling_analysis()
    
    print(f"\n{'='*60}")
    print("ВСЕ ГРАФИКИ УСПЕШНО СОЗДАНЫ!")
    print(f"{'='*60}")
    print("Диаграммы для каждого размера кэша находятся в:")
    print("  - analysis/size_*/charts/")
    print("  - analysis/combined_charts/size_*/")
    print("\nГрафики масштабируемости находятся в:")
    print("  - analysis/combined_charts/scaling_*.png")