import random
import os

os.makedirs("datasetFiles", exist_ok=True)
sizes = [100, 1000, 10000, 100000, 1000000]

for n in sizes:
    data = {
        "random": [random.randint(1, n) for _ in range(n)],
        "sorted": list(range(1, n + 1)),
        "reversed": list(range(n, 0, -1)),
        "duplicates": [random.randint(1, 10) for _ in range(n)]
    }
    
    nearly_sorted = list(range(1, n + 1))
    for _ in range(n // 20):
        i, j = random.randint(0, n - 1), random.randint(0, n - 1)
        nearly_sorted[i], nearly_sorted[j] = nearly_sorted[j], nearly_sorted[i]
    data["nearly_sorted"] = nearly_sorted

    for name, values in data.items():
        with open(f"datasetFiles/{name}_{n}.txt", "w") as f:
            f.write('\n'.join(map(str, values)))