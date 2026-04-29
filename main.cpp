#define _USE_MATH_DEFINES

#include <iostream>
#include <fstream>
#include <cmath> 
#include <algorithm>
#include <random>

struct optionParams
{
  double S;
  double K;
  double r;
  double v;
  double T;
};

double montecarloCallPrice(const int nSim, const optionParams p ){
  double drift = (p.r - 0.5 * p.v * p.v) * p.T; 
  double difusion = p.v * sqrt(p.T);
  double payoffSum = 0.0;

  std::random_device dev;
  std::mt19937 generator(dev());
  std::normal_distribution<double> distribution(0.0, 1.0);

  for (int i = 0; i<nSim ; i++){
    double Z = distribution(generator);
    double SForward = p.S * exp(drift + difusion * Z);
    payoffSum += std::max(SForward - p.K, 0.0);
  }
  return (payoffSum / nSim) * exp(-p.r * p.T);
}


int main(){
  int nSim = 100000;
  optionParams params;
  params.S = 100.0;
  params.K = 100.0;
  params.r = 0.05;
  params.v = 0.2;
  params.T = 1.0;

  double montecarloCallPrice_ = montecarloCallPrice(nSim, params);
  std::cout << "\n montecarlo call price: " << montecarloCallPrice_;
  std::cout << std::endl;
  return 0;

}
