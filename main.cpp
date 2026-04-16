#include <iostream>
#include "include/ArraySequence.h"
#include "include/ListSequence.h"
#include <cassert>
#include <stdexcept>
#include <vector>
#include <chrono>
#include <fstream>
#include <random>

using namespace std;

void qsort(Sequence<int>& a, int l, int r) {
	if (l == r) {
		return;
	}
	int m = (l + r) / 2;
	int l0 = l-1;
	int r0 = r+1;
	int x = a.Get(m);
	int k = 1;
	int q = 1;
	for (int i = l; i<=r; ++i) {
		if (a.Get(i) < x) {
			k = 0;
			int t = a.Get(l0+1);
			a[l0+1] = a.Get(i);
			a[i] = t;
			++l0;
		}
	}
	for (int i = r; i>=l; --i) {
		if (a.Get(i) > x) {

			q = 0;
			int t = a.Get(r0-1);
			a[r0-1] = a.Get(i);
			a[i] = t;
			--r0;
		}
	}
	l0 += k;
	r0 -= q;
	qsort(a, l, l0);
	qsort(a, r0, r);	
}

void msort(Sequence<int>& a, int l, int r) {
	if (l == r) {
		return;
	}
	int m = (l+r) / 2;
	msort(a, l, m);
	msort(a, m+1, r);
	vector<int> c(r-l+1);
	int l0 = l;
	int r0 = m+1;
	int t = 0;
	while (l0 < (m+1) && r0 < (r+1)) {
		if (a.Get(l0) <= a.Get(r0)) {
			c[t++] = a.Get(l0++);
		} else {
			c[t++] = a.Get(r0++);
		}	
	}		
	while (l0 < (m+1)) {
		c[t++] = a.Get(l0++);
	}
	while (r0 < (r+1)) {
		c[t++] = a.Get(r0++);
	}
	for (int i = l; i<=r; ++i) {
		a[i] = c[i-l];
	}
}

void insert(Sequence<int>& a, int& l, int e) {
	a[l++] = e;
	int i = l-1;
	while (a[i] > a[(i-1)/2]) {
		swap(a[i], a[(i-1)/2]);
		i = (i-1)/2;
	} 
}

void extract(Sequence<int>& a, int& l) {
	swap(a[--l], a[0]);
	int i = 0;
	while (2*i + 1 < l) {
		int j = 2*i + 1;
		if (j + 1 < l && a[j+1] > a[j]) {
			j++;
		}
		if (a[i] > a[j]) {
			break;
		} else {
			swap(a[i], a[j]);
			i = j;
		}
	}
}

void hsort(Sequence<int>& a, int q, int n) {
	++n;
	int l = 0;
	for (int i = 0; i < n; ++i) {
		insert(a, l, a.Get(i));
	}
	for (int i = 0; i < n; ++i) {
		extract(a, l);
	}
}

double time_test(void (*mySort)(Sequence<int>&, int, int), Sequence<int>& a) {
	auto t1 = chrono::steady_clock::now();
	mySort(a, 0, a.getLength()-1);
	auto t2 = chrono::steady_clock::now();
	auto d = chrono::duration_cast<chrono::milliseconds>(t2 - t1);
	return d.count();
}

void myRand(Sequence<int>& a, int n) {
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<int> dist(1, 1000000);
	for (int i = 0; i < n; ++i) {
		a.Append(dist(gen));
	}
}

void myTest(Sequence<int>& a, int n) {
	ArraySequence<int> c;
	for (int i = 0; i < n; ++i) {
		c.Append(a.Get(i));
	}
/*	ListSequence<int> d;
	for (int i = 0; i < n; ++i) {
		d.Append(a.Get(i));
	}*/
	cout << "--- Merge ---\n";
	cout << time_test(msort, c) << "ms\n";
	//cout << time_test(msort, d) << "ms\n";
	cout << "--- Quick ---\n";
	for (int i = 0; i < n; ++i) {
		c[i] = a[i];
	//	d[i] = a[i];
	}
	cout << time_test(qsort, c) << "ms\n";
	//cout << time_test(qsort, d) << "ms\n";
	cout << "--- Heap ---\n";
	for (int i = 0; i < n; ++i) {
		c[i] = a[i];
	//	d[i] = a[i];
	}
	cout << time_test(hsort, c) << "ms\n";
	ofstream out("output.txt", ios::trunc);
	out << n << endl;
	for (int i = 0; i < n; ++i) {
		out << c.Get(i) << " ";
	}	
	out.close();
	//cout << time_test(hsort, d) << "ms\n";
}

int main() {
	cout << "Interface options:\n";
	cout << "  1) Check of correctness\n";
	cout << "    a) Variant of sort: 1) Merge 2) Quick 3) Heap\n";
	cout << "    b) Variant of input: 1) Console 2) File input.txt\n";
	cout << "  2) Tests\n";
	cout << "    a) 1) Random input (just enter size of array) 2) Your input from input.txt\n"; 
	cout << "Check(1) or Test(2): ";
	int opt1; cin >> opt1;
	ArraySequence<int> a;
	ListSequence<int> b;
	int n;
	if (opt1 == 1) {
		cout << "Merge(1) or Quick(2) or Heap(3): ";
		int opt2; cin >> opt2;
		cout << "Console(1) or File(2): ";
		int opt3; cin >> opt3;
		if (opt3 == 1) {
			cin >> n;
			int e;
			for (int i = 0; i < n; ++i) {
				cin >> e;
				a.Append(e);
			}
			for (int i = 0; i < n; ++i) {
				b.Append(a.Get(i));
			}
		} else {
			ifstream input("input.txt");
			input >> n;
			int e;
			for (int i = 0; i < n; ++i) {
				input >> e;
				a.Append(e);
			}
			for (int i = 0; i < n; ++i) {
				b.Append(a.Get(i));
			}
			input.close();
		}
		switch (opt2) {
			case 1:
				msort(a, 0, n-1);
				msort(b, 0, n-1);
				cout << "--- Merge Sort ---\n";
				cout << "Sorted array: ";
				for (int i = 0; i < n; ++i) {
					cout << a.Get(i) << " ";
				}
				cout << "\nSorted list: ";
				for (int i = 0; i < n; ++i) {
					cout << b.Get(i) << " ";
				}
				cout << '\n';	
				break;
			case 2:
				qsort(a, 0, n-1);
				qsort(b, 0, n-1);
				cout << "--- Quick Sort ---\n";
				cout << "Sorted array: ";
				for (int i = 0; i < n; ++i) {
					cout << a.Get(i) << " ";
				}
				cout << "\nSorted list: ";
				for (int i = 0; i < n; ++i) {
					cout << b.Get(i) << " ";
				}
				cout << '\n';	
				break;
			case 3:
				hsort(a, 0, n-1);
				hsort(b, 0, n-1);
				cout << "--- Heap Sort ---\n";
				cout << "Sorted array: ";
				for (int i = 0; i < n; ++i) {
					cout << a.Get(i) << " ";
				}
				cout << "\nSorted list: ";
				for (int i = 0; i < n; ++i) {
					cout << b.Get(i) << " ";
				}
				cout << '\n';	
		}
	} else {
		cout << "Random(1) or Input File(2): ";
		int opt2; cin >> opt2;
		if (opt2 == 1) {
			cout << "Enter desirable size of array: ";
			cin >> n;	
			myRand(a, n);	
			myTest(a, n);
		} else {
			ifstream input("input.txt");
			input >> n;
			int e;
			for (int i = 0; i < n; ++i) {
				input >> e;
				a.Append(e);
			}
			input.close();
			myTest(a, n);
		}	
	}
	{
		ArraySequence<int> a;
		assert(a.getLength() == 0);
		a.Append(23);
		assert(a.getLength() == 1);
		assert(a.GetFirst() == 23);
		assert(a.GetLast() == 23);
		assert(a.Get(0) == 23);
		try {
			a.Get(-1);
			assert(false);
		} catch (const std::out_of_range&) {
			
		}
		try {
			a.Get(1);
			assert(false);
		} catch (const std::out_of_range&) {
	
		}
		a.Append(43);
		assert(a.getLength() == 2);
		assert(a.GetFirst() == 23);
		assert(a.GetLast() == 43);
		assert(a.Get(0) == 23);
		assert(a.Get(1) == 43);
		try {
			a.Get(-1);
			assert(false);
		} catch (const std::out_of_range&) {
			
		}
		try {
			a.Get(2);
			assert(false);
		} catch (const std::out_of_range&) {
	
		}	
		a.Prepend(53);
		assert(a.getLength() == 3);
		assert(a.GetFirst() == 53);
		assert(a.GetLast() == 43);
		assert(a.Get(0) == 53);
		assert(a.Get(1) == 23);
		try {
			a.Get(-1);
			assert(false);
		} catch (const std::out_of_range&) {
			
		}
		try {
			a.Get(3);
			assert(false);
		} catch (const std::out_of_range&) {
	
		}
		Sequence<int>* b = a.GetSubsequence(1,2);
		assert(b->getLength() == 1);
		assert(b->GetFirst() == 23);
		assert(b->GetLast() == 23);
		delete b;
	}
	
	{
		ListSequence<int> a;
		assert(a.getLength() == 0);
		a.Append(23);
		assert(a.getLength() == 1);
		assert(a.GetFirst() == 23);
		assert(a.GetLast() == 23);
		assert(a.Get(0) == 23);
		try {
			a.Get(-1);
			assert(false);
		} catch (const std::out_of_range&) {
			
		}
		try {
			a.Get(1);
			assert(false);
		} catch (const std::out_of_range&) {
	
		}
		a.Append(43);
		assert(a.getLength() == 2);
		assert(a.GetFirst() == 23);
		assert(a.GetLast() == 43);
		assert(a.Get(0) == 23);
		assert(a.Get(1) == 43);
		try {
			a.Get(-1);
			assert(false);
		} catch (const std::out_of_range&) {
			
		}
		try {
			a.Get(2);
			assert(false);
		} catch (const std::out_of_range&) {
	
		}	
		a.Prepend(53);
		assert(a.getLength() == 3);
		assert(a.GetFirst() == 53);
		assert(a.GetLast() == 43);
		assert(a.Get(0) == 53);
		assert(a.Get(1) == 23);
		try {
			a.Get(-1);
			assert(false);
		} catch (const std::out_of_range&) {
			
		}
		try {
			a.Get(3);
			assert(false);
		} catch (const std::out_of_range&) {
	
		}
		Sequence<int>* b = a.GetSubsequence(1,2);
		assert(b->getLength() == 1);
		assert(b->GetFirst() == 23);
		assert(b->GetLast() == 23);
		delete b;
	}
}
