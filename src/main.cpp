#include <iostream>
#include <vector>
#include "regression.h"

int main()
{
	/*
	mypoints x ={1,5,10,25,30,50,150};
	mypoints y ={40,300,200,180,80,120,160};

	double slope, intercept;
	computeLinearRegression(x,y,&slope,&intercept);
	std::cout<<"Linear Regression results: ";
	std::cout<<"Number of points: "<<x.size() <<std::endl;
	std::cout<<"Slope (a): "<<std::fixed<<slope<<std::endl;
	std::cout<<"Y-Intercept (b): "<<intercept <<std::endl;
	std::cout<<"Equation: y = "<<slope<<"x + "<<intercept<<std::endl;
	*/
	uint8_t n =MATR_SIZE;
	mat_ext mymatr ={26651.0, 271.0, 7.0,
			3543751.0, 26651.0, 271.0,
			513711251.0, 3543751.0, 26651.0};
	mat_ext myconst = {1080.0,
			   40440.0,
			   4112040.0};
	solveUsingCramersRuleVector(mymatr,myconst,n);
	std::cout<<"Fin";
	return 0;
}
