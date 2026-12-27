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

		int max = k;
		for (int i = k + 1; i < n; i++){
			if (fabs(mat->data[i][k]) > fabs(mat->data[max][k])){
				max = i;
			}
		}
		
		double *tmp = mat->data[k];
		mat->data[k] = mat->data[max];
		mat->data[max] = tmp;

		tmp = b->data[k];
		b->data[k] = b->data[max];
		b->data[max] = tmp;
		
		
		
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

