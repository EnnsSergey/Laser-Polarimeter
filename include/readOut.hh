#ifndef READOUT_HH
#define READOUT_HH

#include <G4Types.hh>
#include "G4SystemOfUnits.hh"
#include <array>
#include <cmath>
#include <vector>
#include "Randomize.hh"
#include "G4GenericMessenger.hh"
class ReadOut
{
	public:

		ReadOut();
		~ReadOut();

		constexpr static size_t XSIZE = 32;    // 32 пада по X
		constexpr static size_t YSIZE = 20;    // 20 падов по Y
		constexpr static G4double X_SIZE = 64*mm; // Размер детектора по X
		constexpr static G4double Y_SIZE = 20*mm;  // Размер детектора по Y
		
		int x_pads, y_pads;
		double pad_x, pad_y;

		double D,K,gap;

		std::array<std::array<double, XSIZE>, YSIZE> charge;
		
		double diffusion(double z);

		std::vector<double> pad_xlims(int i);

		std::vector<double> pad_ylims(int j);

		double prob(int i, int j, double x0, double y0, double r);
	
		void AddCharge(double x, double y, double z, double q);

		void Clear();

	private:
		G4GenericMessenger *gemMess;

};

#endif
