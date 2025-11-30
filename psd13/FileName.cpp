#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const string DEFAULT_FILE = "1.txt";

int** loadGraph(const string& filename, int& n) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "Error: cannot open file " << filename << "\n";
        exit(1);
    }

    fin >> n;

    int** g = new int* [n];
    for (int i = 0; i < n; i++) {
        g[i] = new int[n];
        for (int j = 0; j < n; j++) {
            fin >> g[i][j];
        }
    }

    return g;
}

void greedyColoring(int** g, int n, int* color) {
    bool* used = new bool[n];

    color[0] = 1;

    for (int v = 1; v < n; v++) {
        for (int i = 0; i < n; i++) used[i] = false;

        for (int u = 0; u < n; u++) {
            if (g[v][u] == 1 && color[u] != 0) {
                used[color[u] - 1] = true;
            }
        }

        int col = 1;
        while (col <= n && used[col - 1]) col++;
        color[v] = col;
    }

    delete[] used;
}

int getMaxColor(int* color, int n) {
    int maxC = 0;
    for (int i = 0; i < n; i++)
        if (color[i] > maxC)
            maxC = color[i];
    return maxC;
}

void printColoring(int* color, int n) {
    cout << "Graph coloring result:\n";
    cout << "\nVertex   Color\n";
    cout << "----------------\n";

    for (int i = 0; i < n; i++) {
        cout << (i + 1) << "        " << color[i] << "\n";
    }
}

int main() {
    int n;
    int** graph = loadGraph(DEFAULT_FILE, n);

    int* color = new int[n];
    for (int i = 0; i < n; i++) color[i] = 0;

    greedyColoring(graph, n, color);

    printColoring(color, n);

    int minColors = getMaxColor(color, n);
    cout << "\nMinimum number of colors = " << minColors << "\n";

    for (int i = 0; i < n; i++) delete[] graph[i];
    delete[] graph;
    delete[] color;

    return 0;
}
