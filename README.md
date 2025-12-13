
### I. Gomory–Hu Tree Solver and Plotter

This project implements the Gomory–Hu tree algorithm to find the minimum cut (maximum flow) between all pairs of vertices in a weighted, undirected capacity graph. The project consists of a C++ solver that performs the algorithm and a Python script that visualizes the results of each step in a single, combined plot.
#### For more information about Gomory–Hu Trees visit https://corelab.ntua.gr/seminar/material/2008-2009/2008.10.20.Gomory-Hu%20trees%20and%20applications.slides.pdf
### II. Project Files and Execution

CMakeLists.txt: CMake configuration file.

plot.py: Python script to generate the visualization plots of the proccess of Gomory hu tree construction.

Running the C++ Solver

The C++ file requires CMake (version 3.10+) and a C++ compiler supporting C++20.

Configure (Generate Build Files):

`cmake -S . -B build`


Build (Compile the Code):

`cmake --build build`

Run:

`./build/GomoryHu`


Output: A table comparing the size and runtime (ms) of the four algorithms.

Running the Python Plotter

The Python script requires the networkx and matplotlib libraries, and should be run within a virtual environment.

Virtual Environment Setup (If needed):

`python3 -m venv .venv`


`source .venv/bin/activate`


Install Dependencies:

`pip install networkx matplotlib`


Run the Plotting Script:

`python3 plot.py`


![alt text](image.png)