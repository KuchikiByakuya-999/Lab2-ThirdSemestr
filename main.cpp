#include "Simulation.h"
#include <iostream>
#include <fstream>

using namespace std;

void readInput(Simulation& sim) {
    int N, M, T;
    cin >> N >> M >> T;
    
    sim = Simulation(N, M, T);
    
    int R, W;
    cin >> R >> W;
    
    cout << "Field: " << N << "x" << M << ", Turns: " << T << endl;
    cout << "Prey: " << R << ", Predators: " << W << endl;
    
    // Чтение жертв
    for (int i = 0; i < R; i++) {
        int x, y, d, k;
        cin >> x >> y >> d >> k;
        cout << "Prey " << i << ": (" << x << "," << y << ") dir=" << d << " k=" << k << endl;
        sim.addAnimal(new Prey(x, y, d, k));
    }
    
    // Чтение хищников
    for (int i = 0; i < W; i++) {
        int x, y, d, k;
        cin >> x >> y >> d >> k;
        cout << "Predator " << i << ": (" << x << "," << y << ") dir=" << d << " k=" << k << endl;
        sim.addAnimal(new Predator(x, y, d, k));
    }
}

int main() {
    try {
        Simulation sim(0, 0, 0);
        readInput(sim);
        sim.run();
        cout << "Final state:" << endl;
        sim.printResult();
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}