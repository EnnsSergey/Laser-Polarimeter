#include "readOut.hh"

ReadOut::ReadOut()
{	
	x_pads = 32;    // 32 пада по X
	y_pads = 20;    // 20 падов по Y
	pad_x = 2.0;  // Размер пада по X
	pad_y = 1.0;  // Размер пада по Y

	D = 300.0; // коэффициент диффузии
	K = 35000; // коэффициент усиления
	gap = 0.01; // зазор между падами

	gemMess = new G4GenericMessenger(this, "/gem/", "");
	gemMess -> DeclareProperty("diffusion", D, "diffusion coef");
	gemMess -> DeclareProperty("multiply", K, "multiplication coef");
	gemMess -> DeclareProperty("gap", gap, "gap between pads");
	for(auto& row : charge)
		row.fill(0);
}

ReadOut::~ReadOut(){}

double ReadOut::diffusion(double z) // радиус пятна на детекторе
{
	double r = (D * um) * sqrt(z/cm); // z - расстояние от хита до пада
	return r;
}
std::vector<double> ReadOut::pad_xlims(int i) // определение границ пада по его номеру
{
	double left_lim = -0.5 * pad_x * x_pads + i * pad_x;
	double right_lim = -0.5 * pad_x * x_pads + (i + 1) * pad_x;
	std::vector<double> lims = {left_lim + gap/2, right_lim - gap/2};
	return lims;
}

std::vector<double> ReadOut::pad_ylims(int j)
{
	double left_lim = -0.5 * pad_y * y_pads + j * pad_y;
	double right_lim = -0.5 * pad_y * y_pads + (j + 1) * pad_y;
	std::vector<double> lims = {left_lim + gap/2, right_lim - gap/2};
	return lims;
}
double ReadOut::prob(int i, int j, double x0, double y0, double r) // вычисляет вероятность попадания заряда в пад i,j
{
	std::vector<double> xlims = pad_xlims(i);
	std::vector<double> ylims = pad_ylims(j);

	double arg_x1 = (xlims[0] - x0) / (r * std::sqrt(2));
	double arg_x2 = (xlims[1] - x0) / (r * std::sqrt(2));
	double arg_y1 = (ylims[0] - y0) / (r * std::sqrt(2));
	double arg_y2 = (ylims[1] - y0) / (r * std::sqrt(2));

	double prob_x = 0.5 * std::abs(std::erf(arg_x2) - std::erf(arg_x1));
	double prob_y = 0.5 * std::abs(std::erf(arg_y2) - std::erf(arg_y1));

	double prob = prob_x * prob_y;

	return prob;
}

void ReadOut::AddCharge(double x, double y, double z, double q)
{

	double r = diffusion(z);
	double aq = K * q; // умноженный заряд
	//std::cout << " r = " << r/mm<< std::endl;
	for (int i = 0; i < x_pads; i++)
	{
		for (int j = 0; j < y_pads; j++)
		{
			charge[j][i] += aq * prob(i, j, x, y, r); // [j][i] - порядок индексов

		}

	}
}
void ReadOut::Clear()
{
	for(auto& row : charge)
		row.fill(0);
}



