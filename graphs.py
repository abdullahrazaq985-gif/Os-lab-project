import csv
import matplotlib.pyplot as plt

names = []
waiting = []
turnaround = []
energy = []

# Read C++ results
with open("results.csv", "r") as file:

    data = csv.DictReader(file)

    for row in data:

        names.append(row["Algorithm"])
        waiting.append(float(row["Waiting"]))
        turnaround.append(float(row["Turnaround"]))
        energy.append(float(row["Energy"]))


# Waiting time graph
plt.figure(figsize=(10, 5))
plt.bar(names, waiting)
plt.title("Average Waiting Time")
plt.ylabel("Milliseconds")
plt.xticks(rotation=45)
plt.tight_layout()
plt.show()


# Turnaround time graph
plt.figure(figsize=(10, 5))
plt.bar(names, turnaround)
plt.title("Average Turnaround Time")
plt.ylabel("Milliseconds")
plt.xticks(rotation=45)
plt.tight_layout()
plt.show()


# Energy graph
plt.figure(figsize=(10, 5))
plt.bar(names, energy)
plt.title("Energy Consumption")
plt.ylabel("Joules")
plt.xticks(rotation=45)
plt.tight_layout()
plt.show()

print("All graphs generated!")
