#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
using namespace std;

// Bloque de memoria
struct Block {
    bool free;
    string process;
    int size;
    int req_size;
    int start;

    Block(bool f = true, string p = "", int s = 0, int r = 0, int st = 0)
        : free(f), process(p), size(s), req_size(r), start(st) {}
};

// Tipos de algoritmo
enum Alg { FIRST, BEST, WORST };

// Administrador de memoria
struct Memory {
    vector<Block> blocks;
    int total_size;
    Alg algorithm;
    string alg_name;
    const int ALLOCATION_UNIT = 8;

    // Constructor
    Memory(int size, string alg) {
        total_size = size;
        transform(alg.begin(), alg.end(), alg.begin(), ::tolower);
        algorithm = (alg == "best") ? BEST : (alg == "worst") ? WORST : FIRST;
        alg_name = alg;
        blocks = { Block(true, "", total_size, 0, 0) }; // Todo libre al inicio
    }

    // Unir bloques libres contiguos
    void coalesce() {
        vector<Block> merged;
        for (auto &b : blocks) {
            if (!merged.empty() && merged.back().free && b.free)
                merged.back().size += b.size; // Une bloques libres
            else
                merged.push_back(b);
        }
        blocks = merged;
    }

    // Asignar memoria
    void allocate(string proc, int req) {
        int idx = -1;

        // Selección de bloque libre según algoritmo
        if (algorithm == FIRST) {
            for (int i = 0; i < blocks.size(); i++)
                if (blocks[i].free && blocks[i].size >= req) { idx = i; break; }

        } else if (algorithm == BEST) {
            int best = 1e9;
            for (int i = 0; i < blocks.size(); i++)
                if (blocks[i].free && blocks[i].size >= req && blocks[i].size < best)
                    best = blocks[i].size, idx = i;

        } else if (algorithm == WORST) {
            int worst = -1;
            for (int i = 0; i < blocks.size(); i++)
                if (blocks[i].free && blocks[i].size >= req && blocks[i].size > worst)
                    worst = blocks[i].size, idx = i;
        }

        if (idx == -1) {
            cout << "SIN ESPACIO PARA EL PROCESO: " << proc << "\n";
            return;
        }

        int leftover = blocks[idx].size - req;
        blocks[idx] = Block(false, proc, req, req, blocks[idx].start);

        if (leftover > 0)
            blocks.insert(blocks.begin() + idx + 1, Block(true, "", leftover, 0, blocks[idx].start + req));

    }

    // Liberar proceso
    void free_process(string proc) {
        bool found = false;
        for (auto &b : blocks) {
            if (!b.free && b.process == proc) {
                b = Block(true, "", b.size, 0, b.start); // Marca como libre
                found = true;
                break;
            }
        }
        if (!found) {
            cout << "PROCESO " << proc << " no encontrado.\n";
            return;
        }
        cout << "PROCESO " << proc << " liberado.\n";
        coalesce();
    }

    void print_output() {
        cout << endl;
        cout << "////////////// SALIDA: //////////////\n";
        for (auto &b : blocks) {
            if (b.free) cout << "[Free: " << b.size << "]";
            else cout << "[" << b.process << ": " << b.req_size << "]";
        }
        cout << "\n///////////////////////////////////\n";
        cout << endl;
    }

    void print_fragmentation() {
        int internal_frag = 0;
        int external_frag = 0;

        for (auto &b : blocks) {
            if (b.free) {
                external_frag += b.size; // Espacio libre total
            } else {
                int assigned = ((b.size + ALLOCATION_UNIT - 1) / ALLOCATION_UNIT) * ALLOCATION_UNIT;
                internal_frag += (assigned - b.size);
            }
        }

        cout << "/////// REPORTE FRAGMENTACION /////// \n";
        cout << "Interna: " << internal_frag << " unidades\n";
        cout << "Externa: " << external_frag << " unidades\n";
        cout << "//////////////////////////////////////\n";
        cout << endl;
    }

    // Mostrar todo
    void show_all() {
        print_output();
        print_fragmentation();
        
    }
};

int main() {
    int size;
    string alg;

    cout << "TAMANO MEMORIA: ";
    cin >> size;
    cout << "ALGORITMO A USAR (first / best / worst): ";
    cin >> alg;

    Memory mem(size, alg);

    cout << "COPIE Y PEGUE UNA ENTRADA DE LOS ARCHIVOS DE TEXTO" << endl;
    cin.ignore();
    string line;
    while (getline(cin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        char cmd; string proc; int req;
        ss >> cmd;

        if (cmd == 'A') { ss >> proc >> req; mem.allocate(proc, req); }
        else if (cmd == 'L') { ss >> proc; mem.free_process(proc); }
        else if (cmd == 'M') { mem.show_all(); }

    }
    return 0;
}
