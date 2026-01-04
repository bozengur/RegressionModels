#pragma once
#include <iostream>
#include <vector>
#include <cstdint>

#define MATR_SIZE 3
#define SUBMATR_SIZE 2

using mat_ext  = std::vector<double>;
using mypoints = std::vector<double>;

void computeLinearRegression(mypoints x, mypoints y, double* a, double* b)
{
	double sum_x =0, sum_y =0, sum_xy =0, sum_x_squared =0;
	uint32_t num_points = x.size();

	for (uint32_t i=0; i<num_points; ++i)
	{
		sum_x +=x[i];
		sum_y +=y[i];
		sum_xy +=x[i]*y[i];
		sum_x_squared +=x[i]*x[i];
	}
	double n = num_points;
	*b = (sum_xy*sum_x - sum_y*sum_x_squared) / (sum_x*sum_x -n*sum_x_squared);
	*a = (sum_y - *b*n)/sum_x;
};

mat_ext mysubmatr(SUBMATR_SIZE*SUBMATR_SIZE,0);
#define SUBMATR(i,j) mysubmatr[i*SUBMATR_SIZE +j]

mat_ext tempMatrix(MATR_SIZE*MATR_SIZE,0);
#define TEMPMATR(i,j) tempMatrix[i*MATR_SIZE+j]
mat_ext solutions(MATR_SIZE,0);

void makeSubmatrix(mat_ext matr, uint8_t row, uint8_t col)
{
#define MATR(r,c) matr[(r)*MATR_SIZE+c]

	int di =0;
	int dj =0;
	for (int i=0; i<SUBMATR_SIZE; i++)
	{
		if (row ==i) di =1;
		dj =0;
		for (int j=0; j<SUBMATR_SIZE; j++)
		{
			if (j ==col) dj=1;
			SUBMATR(i,j) = MATR(i+di,j+dj);
		}
	}
};

double computeDeterminantVector(mat_ext matr, uint8_t n)
{
#define LOCALMATR(i,j) matr[(i)*n+j]
	if (n==1) return LOCALMATR(0,0);
	if (n==2) return LOCALMATR(0,0)*LOCALMATR(1,1) -LOCALMATR(0,1)*LOCALMATR(1,0);

	double det =0;
	int sign =1;

	uint8_t target_row =0;
	for (int j =0; j< MATR_SIZE; j++)
	{
		makeSubmatrix(matr, target_row,j);
		det+=sign*LOCALMATR(0,j)*computeDeterminantVector(mysubmatr,n-1);
		sign =-sign;
	}
	return det;
};

void makeTempMatr(mat_ext mymatr, mat_ext myconst, uint8_t col)
{
#define MYMATR(i,j) mymatr[(i)*MATR_SIZE+j]
	for(int i=0; i<MATR_SIZE; i++)
		for (int j=0; j<MATR_SIZE; j++)
			if (j == col) TEMPMATR(i,col) = myconst[i];
			else TEMPMATR(i,j) = MYMATR(i,j);
				
};

void solveUsingCramersRuleVector(mat_ext mymatr, mat_ext myconst, uint8_t n)
{
	double mainDeterminant =computeDeterminantVector(mymatr,n);
	if (mainDeterminant ==0 )
	{
		std::cout<<"The system has no unique solution (determinant is zero).\n";
		return;
	}
	for (uint8_t i=0; i<n; i++)
	{
		makeTempMatr(mymatr, myconst,i);
		solutions[i] = computeDeterminantVector(tempMatrix,n)/mainDeterminant;
	}
	std::cout<<"\nSolutions:\n";
	for (int i=0; i<n; i++)
	{
		printf("x%d = %.2f\n", i+1,solutions[i]);
	}
};





