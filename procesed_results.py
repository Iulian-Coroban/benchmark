import csv
from collections import defaultdict

def clean_name(full_name):
    if "Combinations" in full_name:
        return "ds_extern"
    elif "nearly_sorted" in full_name:
        return "dsg_nearly_sorted"
    elif "sorted" in full_name:
        return "dsg_sorted"
    elif "random" in full_name:
        return "dsg_random"
    elif "reversed" in full_name:
        return "dsg_reversed"
    elif "duplicates" in full_name:
        return "dsg_duplicates"
    return "ds_unknown"

def process_results(input_file, output_file):
    grouped_data = defaultdict(lambda: defaultdict(lambda: {'time': [], 'comp': [], 'swaps': []}))
    algorithms = ["Bubble", "Selection", "Insertion", "Merge", "Quick", "Heap", "StdSort"]
    
    with open(input_file, 'r', encoding='utf-8') as fin:
        for row in csv.DictReader(fin):
            alg = row['algorithm']
            ds_name = clean_name(row['dataset'])
            n = int(row['n'])
            
            grouped_data[(ds_name, n)][alg]['time'].append(float(row['time_ms']))
            grouped_data[(ds_name, n)][alg]['comp'].append(float(row['comparations']))
            grouped_data[(ds_name, n)][alg]['swaps'].append(float(row['swaps']))

    header = ["fisier", "n"]
    for alg in algorithms:
        header.extend([f"{alg}_time", f"{alg}_comp", f"{alg}_swaps"])

    with open(output_file, 'w', newline='', encoding='utf-8') as fout:
        writer = csv.writer(fout)
        writer.writerow(header)
        
        for (ds_name, n) in sorted(grouped_data.keys(), key=lambda x: (x[0], x[1])):
            new_row = [ds_name, n]
            for alg in algorithms:
                data = grouped_data[(ds_name, n)].get(alg)
                if data:
                    avg_time = sum(data['time']) / len(data['time'])
                    avg_comp = sum(data['comp']) / len(data['comp'])
                    avg_swaps = sum(data['swaps']) / len(data['swaps'])
                    new_row.extend([f"{avg_time:.3f}", int(avg_comp), int(avg_swaps)])
                else:
                    new_row.extend(["skip", "skip", "skip"])
            
            writer.writerow(new_row)

process_results("results.csv", "procesed_results.csv")