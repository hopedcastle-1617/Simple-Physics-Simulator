# Simple-Physics-Simulator


![Python](https://img.shields.io/badge/python-3670A0?style=flat-square&logo=python&logoColor=ffdd54) ![C++](https://img.shields.io/badge/c++-%2300599C.svg?style=flat-square&logo=c%2B%2B&logoColor=white) ![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg?style=flat-square) ![GitHub repo size](https://img.shields.io/github/repo-size/hopedcastle-1617/Simple-Physics-Simulator?style=flat-square)


This project is a very simple experiment on how to apply real physics to code, it calculates the repulsion or attraction forces in between nodes based on an adjacency matrix. That matrix can have values in the $-10$ to $10$ range being $0$ a neutral force (neither atracttion nor repulsion), positive values meaning an attraction force in between the nodes and negative values means a repulsion force may act. To a higher (or lower) number the applied force increases.

The project is for everyone interested in beginig to apply real life math or physics to code with the intent of giving a visual representation of its ideas.


## Test Run

https://github.com/user-attachments/assets/78fba30b-8a8d-4408-ba28-5fa879a92ea4


## Authors

- [@hopedcastle-1617](https://github.com/hopedcastle-1617)


## Prerequisites

* Matplotlib
```bash
pip install matplotlib
```
* Pandas
```bash
pip install pandas
```


## Installation

You can either clone my repo with

```bash
git clone https://github.com/hopedcastle-1617/Simple-Physics-Simulator.git
```

or directly copy and paste the `graph.cpp` and `main.py` files; make sure to have them in its own folder.

To run the code you just have to be in the pyhton virtual enviorment a run the python script.

**NOTE: You need to create an exacutable file for the `graph.cpp` file first, if not the `main.py` file won't work.**

## Lessons Learned

The direct applications of physics and math concepts to code-related development, the behavior of the variables and the importance of order in physics motors is also a thing i've learned through this project. Physically visualizing what you want to achieve is a very good way of avoiding simple mistakes, so as a recomendation first model the problem you want to resolve and only then start coding it; if possible, solve that problem before coding it.


## Documentation

[Matplotlib Animation Documentation](https://matplotlib.org/stable/api/animation_api.html)

Notes on related physics problems


## Feedback

If you have any feedback, please reach out to me at perezlopezpablo657@gmail.com


## AI Usage Statement

Google's Gemini was used in this code to review minor errors i wasn't able to understand at those moments and to correct some of the code's redaction for it to look clean and coherent. No code was AI generaten at any moment of this project realization.

Claude Code appears as a collaborator for its contribution to the `.gitignore` file, due to concerns that an important aspect might have been overlooked.
