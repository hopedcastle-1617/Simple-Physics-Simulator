import subprocess
import pandas as pd
import io
import matplotlib.pyplot as plt
import matplotlib.colors as mcolors
import matplotlib.patches as patches
from matplotlib.artist import Artist
from matplotlib.animation import FuncAnimation

# Hardcoded adjacency matrix tooked from graph.cpp
W = [
    [0, 10, 8, 0, -5, 0, 2, 0, 0],
    [10, 0, 9, 1, 0, 0, 0, 0, 0],
    [8, 9, 0, -8, 0, 0, 0, 0, 4],
    [0, 1, -8, 0,  10, 7, 0, 3, 0],
    [-5, 0, 0, 10, 0, 8, 0, 0, 0],
    [0, 0, 0, 7, 8, 0, -6, 0, 0],
    [2, 0, 0, 0, 0, -6, 0, 9, 9],
    [0, 0, 0, 3, 0, 0, 9, 0, 7],
    [0, 0, 4, 0, 0, 0, 9, 7, 0]
]

# List of colors used for the main node circles
ec = ["#E03524", "#F07C12", "#FFC200",
      "#90BC1A", "#21B534", "#0095AC",
      "#1F64AD", "#4040A0", "#903498"]

conections = []
conectionsNegative = []
lineGraph = []
circles = []

# Take the ec list of colors and apply a "washing" method for make them lighter
def colorWash(hex, factor = 0.7):
    r, g, b = mcolors.to_rgb(hex)

    newR = r + (1.0 - r) * factor
    newG = g + (1.0 - g) * factor
    newB = b + (1.0 - b) * factor

    return (newR, newG, newB)

print("Executing script...")
res = subprocess.run(["./graph"], capture_output = True, text = True) # Runs the C++ code

data_stream = io.StringIO(res.stdout)   # Captures the C++ output
df = pd.read_csv(data_stream)           # Creates a DataFrame with the data_stream values
dfGrouped = df.groupby("iteration")     # Grabs the DataFrame and groups them by its iteration number

print("Data ready, initiating render")

firstFrame = dfGrouped.get_group(0)     # This only grabs the 

# Calculates the limits of the window of the video by adding a small gap between the nodes radius and the window itself
xmax = int(df["x"].max() + df["radius"].max() + 1)
xmin = int(df["x"].min() - df["radius"].max() - 1)
ymax = int(df["y"].max() + df["radius"].max() + 1)
ymin = int(df["y"].min() - df["radius"].max() - 1)

fig, ax = plt.subplots()
ax.set_xlim(xmin, xmax)
ax.set_ylim(ymin, ymax)

for i in range(9):
    for j in range(i):
        weight = W[i][j]

        # Create the conection lines between nodes with positive correlation
        if weight > 0:
            line, = ax.plot([], [], color = '#3A86FF', alpha = 0.3, linewidth = 2.0)
            lineGraph.append(line)
            conections.append({
                'nodeLine': line,
                'nodeA': i,
                'nodeB': j
            })
        # Creates the conection lines between nodes with negative correlation
        elif weight < 0:
            lineNegative, = ax.plot([], [], color = '#FB5607', alpha = 0.3, linewidth = 2.0)
            lineGraph.append(lineNegative)
            conectionsNegative.append({
                'nodeLine': lineNegative,
                'nodeA': i,
                'nodeB': j
            })

# This for loop creates the first frame of the video matplotlib need to optimice rendering
for index, fila in firstFrame.iterrows():
    x = fila["x"]
    y = fila["y"]
    r = fila["radius"]

    patch = patches.Circle((x, y), radius = r, ec = ec[index], fc = ec[index])  # Function that creates a circle based in the coordinates and radius given
    shineR = r * 0.3
    shineX = x - (r * 0.4)
    shineY = y + (r * 0.4)

    reflect = colorWash(ec[index], factor = 0.775)
    patch2 = patches.Circle((shineX, shineY), radius = shineR, fc = reflect, alpha = 0.5)

    # Add the circle elements to the rendered window
    ax.add_patch(patch)
    ax.add_patch(patch2)

    circles.append({
        'base': patch,
        'shine': patch2,
        'radius': r
    })

def init():
    ax.axis('off')                      # Cleans the interface
    fig.patch.set_facecolor("#000000")  # Set the back color of the window to black
    ax.set_facecolor("#000000")
    
    modifications = []

    # Add the modifications made to each of the nodes
    for node in circles:
        modifications.append(node['base'])
        modifications.append(node['shine'])

    return modifications + lineGraph

def update(frame):
    it = dfGrouped.get_group(frame)

    for index, fila in it.iterrows():
        newX = fila["x"]
        newY = fila["y"]
        numNodo = int(fila["nodo"])

        # Updates all of the nodes coordinates to the new ones
        base = circles[numNodo]
        base['base'].set_center((newX, newY))

        gap = base['radius'] * 0.4
        base['shine'].set_center((newX - gap, newY + gap))

    # This loop updates the conection lines between nodes with positive correlation to the new coordinates every frame
    for coordinates in conections:
        idA = coordinates['nodeA']
        idB = coordinates['nodeB']

        xA, yA = circles[idA]['base'].center
        xB, yB = circles[idB]['base'].center

        coordinates['nodeLine'].set_data([xA, xB], [yA, yB])

    # This loop updates the conection lines between nodes with negative correlation to the new coordinates every frame
    for coordinates in conectionsNegative:
        idAn = coordinates['nodeA']
        idBn = coordinates['nodeB']

        xAn, yAn = circles[idAn]['base'].center
        xBn, yBn = circles[idBn]['base'].center

        coordinates['nodeLine'].set_data([xAn, xBn], [yAn, yBn])

    modifications = []

    for node in circles:
        modifications.append(node['base'])
        modifications.append(node['shine'])

    return modifications + lineGraph

# Creates the video and then saves it to the current folder
ani = FuncAnimation(fig, update, frames = int(df["iteracion"].max() + 1), init_func = init, blit = True)
print("Saving video...")
ani.save("graph_simulation.mp4", fps = 60, writer = "ffmpeg")   # Because of the for loop in graph.cpp it'll create a 20 second video with a framerate of 60 fps
print("Video ready.")