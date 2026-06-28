openmp:
	g++ openmp_lud.cpp -fopenmp -o openmp_lud

seq:
	g++ seq_lud.cpp -o seq_lud
	
gen:
	g++ generate_random_matrix.cpp -o gen

pthread:
	g++ pthread_lud.cpp -lpthread -o pthread_lud

verify:
	g++ verify.cpp -o verify

clean:
	rm -rf gen verify openmp_lud pthread_lud seq_lud