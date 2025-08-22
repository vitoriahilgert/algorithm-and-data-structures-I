#include <iostream>
using namespace std;


void InsertionSort(int v[], int N) {
	for (int i = 1; i < N; i++) { 
		
		int j = i;
	
		while (j > 0 && v[j] < v[j-1] ) {
			int aux = v[j - 1];
			v[j - 1] = v[j];
			v[j] = aux;
			j--;
        }
	
	}	

    for (int k = 0; k < N; k++) {
        cout << v[k] << " ";
    }
}

/*
void InsertionSort(int v[], int N) {
	for (int i = 1; i < N; i++) { 
		
		int j = i;
	
		while (j > 0 && v[j] < v[j-1]) {
			int aux = v[j];
			v[j] = v[j - 1];
			v[j - 1] = aux;
			j -= 1;
		}
	
	}

    for (int k = 0; k < N; k++) {
        cout << v[k] << " ";
    }	
}
*/

int main() {
    int vetor[6] = {90, 29, 7, 12, 34, 47};
    InsertionSort(vetor, 6);

}
