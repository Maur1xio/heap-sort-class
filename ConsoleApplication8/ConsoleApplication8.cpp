#include <iostream>
#include <string>
#include <vector>

using namespace std;


//Ejercicio 3: Control de inventario por nivel de demanda

class Producto
{
public:
	int demanda;
	string nombre;
	Producto(int demanda, string nombre) {
		this->demanda = demanda;
		this->nombre = nombre;
	}
	~Producto() {}

	void print() {
		cout << "=========================" << endl;
		cout << "Nombre: " << nombre << endl;
		cout << "Demanda del producto: " << demanda << endl;
		cout << "=========================" << endl;
	}
};

int left(int i) { return 2 * i + 1; }
int right(int i) { return 2 * i + 2; }

//AQUÍ DEFINIMOS EL ORDEN
//DE MENOR A MAYOR -> ">"
//DE MAYOR A MENOR -> "<"
void maxHeapify(vector<Producto>& A, int n, int i) {
	int l = left(i);
	int r = right(i);
	int leargest = 0;

	//CÓDIGO que haga que leargest sea el nodo por el cual haremos swap el i
	if (l <= (n-1) && A[l].demanda < A[i].demanda) {leargest = l;}
	else leargest = i;
	if (r <= (n - 1) && A[r].demanda < A[leargest].demanda) { leargest = r; }

	if (leargest != i) {
		swap(A[i], A[leargest]);
		maxHeapify(A, n, leargest);
	}
}

void buildMaxHeap(vector<Producto>& A, int n) {
	for (int i = n/2 - 1; i >= 0; i--) maxHeapify(A, n, i);
}

void HeapSort(vector<Producto>& A) {
	int n = A.size();
	buildMaxHeap(A, n);
	for (int i = n-1; i > 0; i--){
		swap(A[0], A[i]);
		maxHeapify(A, --n, 0);
	}
}

int main() {
	vector<Producto> productos;

	for (int i = 0; i < 10; i++){
		int demandai = (rand() + 500) % 500;
		int id = i + 1;
		productos.push_back(Producto(demandai, "Producto #" + to_string(id)));
	}


	HeapSort(productos);

	for (auto& x : productos)  x.print();

	cin.get();

}
