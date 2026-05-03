#include <iostream>
#include <fstream>
#include <string>
using namespace std;

enum Type { CHARTER, TRANZIT, STYKOVKA };

struct Time {
    int h;
    int m;
};

struct flight {
    string destination;
    Time departure;
    Time arrival;
    int time_flight;
    int cost;
    Type type;
};

string typeToString(Type t) {
    if (t == CHARTER) return "charter";
    if (t == TRANZIT) return "tranzit";
    return "stykovka";
}

void printFlight(flight f) {
    cout << f.destination << " "
        << f.departure.h << ":" << f.departure.m << " "
        << f.arrival.h << ":" << f.arrival.m << " "
        << f.time_flight << " "
        << f.cost << " "
        << typeToString(f.type) << endl;
}

void printArray(flight arr[], int size) {
    for (int i = 0; i < size; i++) {
        cout << i + 1 << ") ";
        printFlight(arr[i]);
    }
}

int filterKT(flight f[], flight g[], int size) {
    int j = 0;
    for (int i = 0; i < size; i++) {
        if (f[i].destination[0] == 'K' && f[i].type == TRANZIT) {
            g[j++] = f[i];
        }
    }
    return j;
}

void bubbleSort(flight arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1; j++) {
            if (arr[j].time_flight > arr[j + 1].time_flight) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void printByIndex(flight arr[], int size) {
    int index;
    cout << "Enter flight index: ";
    cin >> index;
    index--;

    if (index >= 0 && index < size) {
        printFlight(arr[index]);
    }
    else {
        cout << "Wrong index!" << endl;
    }
}

void printNightCharter(flight f[], int size) {
    int count = 0;
    cout << "\nNight charter flights:\n";

    for (int i = 0; i < size && count < 5; i++) {
        if (f[i].type == CHARTER &&
            (f[i].departure.h < 6 || f[i].departure.h > 22)) {
            printFlight(f[i]);
            count++;
        }
    }
}

void changeFlight(flight f[], int size) {
    int index;
    cout << "\nEnter flight number to change (1-20): ";
    cin >> index;
    index--;

    if (index < 0 || index >= size) {
        cout << "Wrong index!" << endl;
        return;
    }

    cout << "New destination: ";
    cin >> f[index].destination;

    cout << "New departure (h m): ";
    cin >> f[index].departure.h >> f[index].departure.m;

    cout << "New arrival (h m): ";
    cin >> f[index].arrival.h >> f[index].arrival.m;

    cout << "New duration: ";
    cin >> f[index].time_flight;

    cout << "New cost: ";
    cin >> f[index].cost;

    int t;
    cout << "Type (0=charter,1=tranzit,2=stykovka): ";
    cin >> t;
    f[index].type = (Type)t;
}

int filterCheapTransfer(flight f[], flight h[], int size, int N) {
    int k = 0;
    for (int i = 0; i < size; i++) {
        if (f[i].type == STYKOVKA && f[i].cost < N) {
            h[k++] = f[i];
        }
    }
    return k;
}

void writeToTextFile(flight f[], int size) {
    ofstream out("flights.txt");
    for (int i = 0; i < size; i++) {
        out << f[i].destination << " "
            << f[i].departure.h << " " << f[i].departure.m << " "
            << f[i].arrival.h << " " << f[i].arrival.m << " "
            << f[i].time_flight << " "
            << f[i].cost << " "
            << f[i].type << endl;
    }
    out.close();
}

void readFromTextFile(flight f[], int size) {
    ifstream in("flights.txt");
    for (int i = 0; i < size; i++) {
        in >> f[i].destination
            >> f[i].departure.h >> f[i].departure.m
            >> f[i].arrival.h >> f[i].arrival.m
            >> f[i].time_flight
            >> f[i].cost
            >> (int&)f[i].type;
    }
    in.close();
}

void writeBinary(flight f[], int size) {
    ofstream out("flights.bin", ios::binary);
    out.write((char*)f, sizeof(flight) * size);
    out.close();
}

void readBinary(flight f[], int size) {
    ifstream in("flights.bin", ios::binary);
    in.read((char*)f, sizeof(flight) * size);
    in.close();
}

int main() {

    flight f[20] = {
        {"Kazan",{9,0},{11,0},200,5000,TRANZIT},
        {"Moscow",{2,0},{5,0},200,4000,CHARTER},
        {"Kiev",{7,0},{9,0},200,3000,TRANZIT},
        {"Krasnodar",{10,0},{13,0},300,6000,TRANZIT},
        {"Berlin",{12,0},{15,0},300,7000,CHARTER},
        {"Kursk",{6,0},{8,0},200,3500,TRANZIT},
        {"Paris",{14,0},{18,0},400,9000,CHARTER},
        {"Kaliningrad",{11,0},{14,0},300,6500,TRANZIT},
        {"London",{15,0},{19,0},400,10000,CHARTER},
        {"Khabarovsk",{5,0},{9,0},400,8000,TRANZIT},
        {"Tokyo",{16,0},{22,0},600,15000,CHARTER},
        {"Kirov",{7,0},{9,0},200,3200,TRANZIT},
        {"Rome",{13,0},{17,0},400,8500,CHARTER},
        {"Kostroma",{8,0},{10,0},200,3000,TRANZIT},
        {"Madrid",{14,0},{18,0},400,9500,CHARTER},
        {"Kemerovo",{9,0},{12,0},300,5500,TRANZIT},
        {"Dubai",{17,0},{23,0},600,20000,CHARTER},
        {"Kazan",{10,0},{13,0},300,5200,STYKOVKA},
        {"Oslo",{12,0},{16,0},400,8800,CHARTER},
        {"Kiev",{6,0},{8,0},200,3100,STYKOVKA}
    };

    cout << "ALL FLIGHTS:\n";
    printArray(f, 20);

    flight g[20];
    int gSize = filterKT(f, g, 20);
    bubbleSort(g, gSize);

    cout << "\nFiltered (K + tranzit) sorted:\n";
    printArray(g, gSize);

    printByIndex(f, 20);
    printNightCharter(f, 20);
    changeFlight(f, 20);

    cout << "\nAfter change:\n";
    printArray(f, 20);

    flight h[20];
    int hSize = filterCheapTransfer(f, h, 20, 6000);

    cout << "\nCheap transfers:\n";
    printArray(h, hSize);

    writeToTextFile(f, 20);
    readFromTextFile(f, 20);

    cout << "\nFrom text file:\n";
    printArray(f, 20);

    writeBinary(f, 20);
    readBinary(f, 20);

    cout << "\nFrom binary file:\n";
    printArray(f, 20);

    return 0;
}