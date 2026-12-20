import matplotlib.pyplot as plt

flags = ['-O0', '-O1', '-O2', '-O3', '-O3 -march=native']
times = [0.828, 0.341, 0.249, 0.276, 0.258]

plt.figure(figsize=(8, 4.5))
bars = plt.bar(flags, times, color=['#8e9aaf', '#5c7cfa', '#40c057', '#fab005', '#fd7e14'])
plt.ylabel('Время, нс/элемент')
plt.xlabel('Флаги компиляции (GCC 15.2.0)')
plt.title('Зависимость скорости сложения массивов от флагов оптимизации')
plt.grid(axis='y', linestyle='--', alpha=0.5)

for bar, t in zip(bars, times):
    plt.text(bar.get_x() + bar.get_width() / 2, t + 0.015, f'{t:.3f}',
             ha='center', va='bottom', fontsize=9)

plt.tight_layout()
plt.savefig('optbench.png', dpi=150)
