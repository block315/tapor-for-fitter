import matplotlib.pyplot as plt
import numpy as np
import pandas as pd
import pathlib
import glob

## Enter csv number
## 11-27 starts from 10
## 11-28 starts from 43
## max 112
graph_number = 112 # Edit this line for graph

current_dir = str(pathlib.Path(__file__).parent.parent.resolve())

csv_files = glob.glob(current_dir+"/data/*/*.csv")

index = 0
for _csv_file in csv_files:
    csv_file_for_plot = pd.read_csv(_csv_file, names=['sec', 'linear_pot'], header=None)
    if index == graph_number:
        break
    index += 1

plt.xlabel("second")
x = csv_file_for_plot['sec']
print(x)
x = x.apply(lambda val : (val-x[0])/1000.0)
plt.xlim([0, max(x)])
plt.ylabel("linear distance")
y = csv_file_for_plot['linear_pot']
plt.ylim([0, 5000])

plt.title(_csv_file.split("data")[1])
plt.plot(x,y)
plt.show()