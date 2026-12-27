#include "gauss.h"
#include <math.h>

/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */
int eliminate (Matrix *mat, Matrix *b){
	
	int n = mat->r;
	int j;
	double m;
	
	for (int k = 0; k < n; k++){
		
		int p =k;
		double najw = fabs(mat->data[k][k]);
		for(int w = k + 1; w <n; w++){
			if(fabs(mat->data[w][k]) > najw){
				najw = fabs(mat->data[w][k]);

				p = w;
			}
		}

		if(p != k){
			double pom;
			for(j = 0; j < n; j++){
				pom = mat->data[k][j];
				mat->data[k][j] = mat->data[p][j];
				mat->data[p][j] = pom;
			}
			pom = b->data[k][0];
			b->data[k][0] = b->data[p][0];
			b->data[p][0] = pom;
		}

				if (mat->data[k][k] == 0) {
			return 1;
		}
		
		for (int i = k + 1; i < n; i++){
			m = mat->data[i][k] / mat->data[k][k];

			for (j = k; j < n; j++){
				mat->data[i][j] = mat->data[i][j] - m * mat->data[k][j];
			}
			b->data[i][0] = b->data[i][0] - m * b->data[k][0];
		}
	}

	return 0;
}

