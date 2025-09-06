#include <iostream>

double temp = -1.0, lum = -1.0, mass = -1.0 /*in multiples of the earth's mass*/, life = -1.0, rotrate /* in earth days at the equator*/ = -1.0, radius /*in kilometres*/ = -1.0, distance /*in kilometres from earth*/ = -1.0, density /*in grams per centimeters cubed*/= -1.0, age = -1.0, brightness = -1.0, solarmass = -1.0;

double *temp_ptr = &temp, *mass_ptr = &mass, *life_ptr = &life, *radius_ptr = &radius, *distance_ptr = &distance, *density_ptr = &density, *brightness_ptr = &brightness, *lum_ptr = &lum;

double *pointer_array[] = {temp_ptr, mass_ptr, life_ptr, radius_ptr, distance_ptr, density_ptr, brightness_ptr, lum_ptr};
const char *temp_name = "Temperature", *mass_name = "Mass in earths", *life_name = "Lifetime in years", *radius_name = "Radius in Earths", *distance_name = "Distance in kilometers", *density_name = "Density in kilograms per cubic meter", *brightness_name = "Brightness in watts per square meter as seen from earth", *lum_name = "Luminosity in Watts";
const char* pointer_names[] = {temp_name, mass_name, life_name, radius_name, distance_name, density_name, brightness_name, lum_name};

const float sun_temp = 5778.0f, sun_mass = 333000.0f, sun_life = 1e10f, sun_rotrate = 25.0f, sun_radius = 696340.0f, sun_lum = 3.828e26f, sun_distance = 1.496e8f, sun_density = 1.408f, sun_age = 4.6e9f;
const char sun_colour[] = {"white"}, sun_composition[] = {"hydrogen, helium, oxygen, iron"};

const double PI = 3.141592653589793;
const double sunmassKG = 2e30;
bool show = false;
char colour[15];
char composition[50];
const float wienconst = 2897000.0f;
double exponent(double input, double exp);

bool temp_re = false, lum_re = false, mass_re = false, radius_re = false, distance_re = false, density_re = false;
char* input_check();
double char_convert(const char* input);
double wien(float wavelength);
char* colour_fromtemp(const double temperature);
void check_var(bool show = false);
double lum_calc(double temperature_input, double radius_meters);
double radiusCalc(double temperature, double luminosity);
double massTolum(double massInput);
double ln(double x, int terms);
double expfunc(double x, int terms);
bool rewrite(){
	char res;
	do{
	std::cout << "Do you want to re-write the data? (y/n) ";
	std::cin >> res;
	}
	while(res != 'n' && res != 'y');
	bool result = res == 'y'? true : false;
	return result;
};

int show_variables(){
	int arrayspace = 8;
	for(int i = 0; i <= arrayspace; i++){
		if(*pointer_array[i] == -1){std::cout << "No data\n";}
		else{
		std::cout << pointer_names[i] << ": " << *pointer_array[i] << '\n';
		};
	};
	return 0;
};
void temp_calc(){
	writewavelength:
	if(temp == -1.0){
		std::cout << "\nWhat is the peak wavelength in nanometers (example: our sun's peaks at 500 nanometers)\n";	
		char* cin_input;
		do{			
			cin_input = input_check();
		}while(cin_input == nullptr);
		double char_value = char_convert(cin_input);
		float kelvin = wien(char_value);
		temp = kelvin;
		std::cout << "Estimated surface temperature of star " << kelvin << " degrees kelvin ";
		std::cout << "or " << kelvin - 273.15 << " degrees celsius" << '\n';
		std::cout << "The sun's is: " << sun_temp << " degrees kelvin\n";
		delete[] cin_input;
		}
		else{
			bool rewrite_bool = rewrite();
			if(rewrite_bool){
				std::cin.get();
				temp = -1;
				goto writewavelength;
			}
			else{
			std::cout << temp << " degrees kelvin ";
			std::cout << "or " << temp - 273.15 << " degrees celsius" << '\n';
			std::cout << "The sun's is: " << sun_temp << " degrees kelvin\n";
		};
	};
};

void check_var(bool show){
	if(temp > -1 /*|| show*/){
		if(lum != -1){
			if(!radius_re){radius = radiusCalc(temp, lum);};
			}
			else{
				radius = radius;
				std::cout << radius;
			};
		std::cout << temp;
		colour_fromtemp(temp);
		char* colourptr = colour;
		std::cout << "The likely colour of this star is " << colourptr << "\n";
		std::cout << "Our sun's colour is: " << sun_colour << "\n";
		if(radius != -1){
			if(lum == -1){
				lum_calc(temp, radius);
				};
			};
		};
	if(mass > -1 /* || show*/){
		if(lum == -1 || show){
			double localsum;
			localsum = exponent(solarmass, 3.5);
			lum = sun_lum * localsum;
			std::cout << "The star's approximate luminosity in watts based on its mass is " << lum << "\n";
			std::cout << "Our Sun's luminosity is " << sun_lum << " watts\n";
			};
		};
		if(radius <= -1 /*|| show*/){
			if(!radius_re){
				radius = exponent(solarmass, 0.8);
				radius *= sun_radius;
				std::cout << "The probable radius of this star based on its mass in kilometers is " << radius << "\n";
				std::cout << "Our sun's radius in kilometers is " << sun_radius << "\n";
			}
			else{
				radius = radius;
				std::cout << radius;
			};
		};	
		if(temp <= -1 /*|| show*/)
		{
			temp = sun_temp * exponent(solarmass, 0.475);
			std::cout << "The propable surface temperature of this star in degrees kelvin based on its mass is: " << temp << "\n";
			colour_fromtemp(temp);
			char* colourptr = colour;
			std::cout << "The likely colour of this star based on its temperature is " << colourptr << "\n";
			std::cout << "Our sun's colour is: " << sun_colour << "\n";
		};
		if(life == -1 /*|| show*/){
			life = 10e9 / (exponent(solarmass, 2.5));
			std::cout << "This star's lifetime is approximately " << life << " years\n";
			std::cout << "Our sun's lifetime is approximately " << sun_life << " years\n";
		};
	if(life != -1)
	{

	};
	if(rotrate != -1)
	{

	};
	if(radius != -1 /*|| show*/)
	{
		if(temp != -1 /*|| show*/){ // Now the luminosity may be determined.
			if(lum == -1 || show)lum_calc(temp, radius);
		};
		if(mass != -1 && density == -1/* || show*/) {
			if(!density_re){density = (solarmass * sunmassKG) / (4 / 3 * PI * exponent((1000 * radius), 3));
			}
			else{
				std::cout << radius;};
			std::cout << "The star's probable density based on its radius and mass is " << density << " kg per meter cubed.\n";
		};		
	};
	if(lum != -1)
	{

	};
	if(distance != -1 /*|| show*/){
		double lum1 = (4 * PI) * (distance * distance);
		brightness = lum / lum1;
		std::cout << "\nThis star's brightness as seen from earth would probably be " << brightness << " watts per square meter\n";
		if(radius == -1 && temp != -1 || show && !radius_re){radius = radiusCalc(temp, lum);};
	};
	if(density != -1)
	{

	};
	if(age != -1)
	{

	};
	if(lum != -1)
	{

	};
};
//main
int main(){
	int switchint;
	std::cout << "What properties can you determine about the star?\n";
	std::cout << "This calculator will use the information provided to calculate other properties of the star. When you have input all of the data you will be able to get the calculator to determine the star\n";
	bool redo = false;
	bool start = true;
	insertdata:
	if(!start)check_var(true);
	start = false;
	std::cout << "\nmass 1\nwavelength/colour 2\nradius 3\ntemperature 4\ndensity 5\ndistance 6\nmore info 7\nshow star properties and characterise 8\n";
	std::cin >> switchint;
	std::cin.get();
	redo = false;
	switch(switchint){
		case 1: //mass
			{
				redo = true;
				writemass:
				if(mass == -1){
					char* cin_input;	
					int selection;
					float divider;
					float sunmassVar;
					do{
						std::cout << "Enter the star's mass in tonnes (0), kilograms (1), or solar masses (2): ";
						std::cin >> selection;
					}while(selection != 0 && selection != 1 && selection != 2);
					if(selection == 0){
						divider = 6.006e21;
					}
					else if(selection == 1) {
						divider = 5.97e24;
					}
		 			else{
						divider = 333000;
					};	
					std::cin.get();
					std::cout << "Enter the mass: ";
					do{			
						cin_input = input_check();
					}while(cin_input == nullptr);
					double char_value = char_convert(cin_input);		
					mass = char_value;	
					sunmassVar = mass * divider;
					mass = sunmassVar;
					solarmass = sunmassVar / sun_mass;
					std::cout << "\n";
				}
				else{	
					bool rewrite_bool = rewrite();
					if(rewrite_bool){ 
						mass_re = true;
						std::cin.get();
						mass = -1;
						goto writemass;
					}	
					else{
						std::cin.get();
						std::cout << "This star's mass is " << mass << '\n';
					goto insertdata;};
				};
			goto insertdata;}	
		break;

		/*case 1: //rotation rate
			{
				writerotrate:
				if(rotrate == -1){
					char* cin_input;
perties of our sun:\n";
					do{			
						char* cin_input;cin_input = input_check();
					}while(cin_input == nullptr);
					double char_value = char_convert(cin_input);
					rotrate = char_value;
					delete[] cin_input;
					}
				else{
					bool rewrite_bool = rewrite();
					if(rewrite_bool){
						std::cin.get();
						rotrate = -1;
						goto writerotrate;
					};
				};
				goto insertdata;
			}
		break;*/

		case 2: //wavelength
			{
				redo = true;
				temp_calc();	
				goto insertdata;
			} 
		break;
		case 3: //radius
			{
				redo = true;
				writeradius:
				if(radius == -1){
				char* cin_input;
					std::cout << "\nWhat is the radius of the star in meters: ";
					do{			
						cin_input = input_check();
					}while(cin_input == nullptr);
					double char_value = char_convert(cin_input);
					radius = char_value;
					if(temp == -1)std::cout << "\nWith the radius of the star defined, other properties may be determined if some other properties are known\n";
					delete[] cin_input;
				}
				else{
					bool rewrite_bool = rewrite();
					if(rewrite_bool){
						radius_re = true;
						std::cin.get();
						radius = -1;
						goto writeradius;
					}
					else{
					std::cin.get();
					goto insertdata;
					};
				};
				goto insertdata;
			}
		break;

		case 4: //temperature 
			{
				redo = true;
				writetemp:
				if(temp == -1){
					std::cout << "Insert the star's temperature in degrees kelvin\n";
					char* cin_input;
					do{			
						cin_input = input_check();
					}while(cin_input == nullptr);
					double char_value = char_convert(cin_input);
					temp = char_value;
					delete[] cin_input;
					std::cout << "This star has a surface temperature of " << temp << "Degrees kelvin\n";
					}
				else{
					bool rewrite_bool = rewrite();
					if(rewrite_bool){
						temp_re = true;
						std::cin.get();
						temp = -1;
						goto writetemp;
						}
					else{
						std::cin.get();
						goto insertdata;
						std::cout << temp << " degrees kelvin ";
					};
				};		
			goto insertdata;
			};
		break;

		case 5: //density
			{
				redo = true;
				writedensity:
				if(density == -1){
					std::cout << "Insert density in kg per meter cubed\n";
					char* cin_input;
						do{			
							cin_input = input_check();
						}while(cin_input == nullptr);
						double char_value = char_convert(cin_input);
						density = char_value;
						delete[] cin_input;
						std::cout << "The density of this star is " << density << "kg per meter cubed\n";
					goto insertdata;
				}
				else{
					bool rewrite_bool = rewrite();
					if(rewrite_bool){
						density_re = true;
						std::cin.get();
						density = -1;
						goto writedensity;
					}
					else{
						std::cin.get();
						goto insertdata;
						std::cout << "The density of this star is " << density << "kg per meter cubed\n"; 
					};
				};
			}
		break;

		//case 6: //age
			/*{	
				if(age == -1){
					char* cin_input;
					do{			
						cin_input = input_check();
					}
					while(cin_input == nullptr);
					double char_value = char_convert(cin_input);
					age = char_value;
					delete[] cin_input;
					goto insertdata;
				};
			}
		break;
*/
		case 6: //distance
			{
				redo = true;
				writedistance:
				if(distance == -1){
					float divider_dist;
					const char* type = nullptr;
					int selection;
					char meters[] = "meters", kilometers[] = "kilometers", light_years[] = "light years";
					char* cin_input;	
					
					do{
						std::cout << "Enter the distance in either meters (0), kilometers (1), or lightyears (2): ";
						std::cin >> selection;
					}while(selection != 0 && selection != 1 && selection != 2);
					if(selection == 0){
						divider_dist = 1;
						type = meters;
						std::cout << "Distance from earth in " << type << '\n';
					}
					else if(selection == 1) {
					        divider_dist = 1000;
					        type = kilometers;
						std::cout << "Distance from earth in " << type << '\n';
					}
		 			else{
						divider_dist = 9.461e12 * 1000;
						type = light_years;
						std::cout << "Distance from earth in " << type << '\n';
					};
					std::cin.get();
					do{			
						cin_input = input_check();
					}while(cin_input == nullptr);
					double char_value = char_convert(cin_input);
					distance = char_value * divider_dist;
					std::cout << "The star's distance from earth in meters is " << distance << " or " << ((distance / 1000) * 0.621371) << " miles\n";
					std::cout << "\nOur sun's distance is " <<  sun_distance << "/" << (sun_distance * 0.621371) << "\n";
					if(brightness == -1)std::cout << "\nWith the distance of the star from earth defined, other properties may be determined if some other properties are known\n";
					delete[] cin_input;
				}
				else{
					bool rewrite_bool = rewrite();
					if(rewrite_bool){
						distance_re = true;
						distance = -1;
						goto writedistance;
					}
						else{
							std::cout << "The star's distance from earth is in meters is " << distance << " or " << ((distance / 1000) * 0.621371) << " miles\n";
							std::cout << "\nOur sun's distance is " <<  sun_distance << "/" << (sun_distance * 0.621371) << "\n";
							std::cin.get();
							goto insertdata;
					};
				};
				goto insertdata;
			}
		break;

		/*case 8: //composition
			{
				goto insertdata;
		}*/	

		case 7:
			{
				std::cout << "Properties of our sun:\n";
				std::cout << "Our sun's temperature: " << sun_temp << " degrees kelvin" << '\n';
				std::cout << "Our sun's mass is: " << sun_mass << " times the mass of the Earth\n";
				std::cout << "Our sun's life span is: " << sun_life << " years\n";
				std::cout << "Our sun's rotation rate is: " << sun_rotrate << " days along the equator\n";
				std::cout << "Our sun's radius is: " << sun_radius << " kilometres\n";
				std::cout << "Our sun's luminosity is: " << sun_lum << " watts\n";
				std::cout << "Our sun's distance from earth is: " << sun_distance << " kilometers\n";
				std::cout << "Our sun's density is: " << sun_density << " grams per centimeter cubed\n";
				std::cout << "Our sun's age is: " << sun_age << " years old\n";
			        std::cout << "Our sun's colour is yellow\n";
				std::cout << "Our sun is composed of 78% hydrogen, 27.1% helium, 0.97% oxygen, 0.40% carbon, 0.13% neon, 0.0096% nitrogen, 0.076% magngesium, 0.072% iron, 0.070% silicon\n";
				goto insertdata;
			}
		case 8:
			{
				redo = true;
				show_variables();
			};
		default: goto insertdata;
	};
};

enum colour_enum {
	Blue,	
	Bluewhite,
	White,
	Yellowwhite,
	Yellow,
	Orange,
	Red,
};

enum star_type{
	Otype,
	Btype,
	Atype,
	Ftype,
	Gtype,
	Kype,
	Mtype,
	Red_Giant,
	Blue_Giant,
	Yellow_Giant,
	Red_Supergiant,
	Blue_Supergiant,
	Yellow_Supergiant,
	White_Dwarf,
	Neutron_Star,	
	Pulsar,	
};

//check if the input is only numbers.
char* input_check(){
	bool dot = false;
	bool isNumber = true;
	char* input = new char[20];
	std::cin.getline(input, 20);
	for(int i = 0; input[i] != '\0'; ++i){
		if(input[i] >= '0' && input[i] <= '9' || input[i] == '.'|| input[i] == ' ' || input[i] == ','){
			if(input[0] == '\0'){
				isNumber = false;
				break;
			};
			if(input[i] == '.'){
				if(dot){
					isNumber = false;
					break;
				}
				else {dot = true;};
			};
		}
		else{
			isNumber = false;
			break;
		};
	};
	if(isNumber == true){
		return input;
	} else {
		std::cout << "Invalid input\n";
		delete[] input;
		return nullptr;
	};
};
//turn char array into float.
double char_convert(const char* input){	
	double result = 0.0;
	float decimal = 0.0f;
	float divisor = 10.0f;
	bool negative = false;
	bool past_decimal = false;
	if(*input == '-') 
	{negative = true;
	++input;}
	while(*input != '\0') {
		if(*input == '.') {past_decimal = true;
		} else if (*input >= '0' && *input <= '9'){
			int digit = *input - '0';
			if(!past_decimal) { result = result *10 + digit;
			}else {
				decimal += digit/divisor;
				divisor *= 10;
			};	
		}
		else if(*input == ',' || *input == ' '){
			;
			}
			else{ break;};
		++input;
	}
	result += decimal;
	return negative ? -result : result;
};

//using wavelengths in nanometers
double wien(float wavelength){
	if(temp != -1) return temp;
	float Temperature;
	float divpower = wienconst; 
	Temperature = divpower / wavelength; 
	return Temperature;
};

const char* colourenum_tofunc(colour_enum insert_colour);

//star's colour from its temperature
char* colour_fromtemp(const double temperature) {
	colour_enum starcolour;
	const char* literal;
	if(colour[1] != '\0'){return colour;}; 
	if(temperature <= 3000) {
		starcolour = Red;
	}
	else if(temperature > 3000 && temperature < 4000) {
		starcolour = Orange;
	}
	else if(temperature > 4000 && temperature < 5800) {
		starcolour = Yellow;
	}
	else if(temperature > 5800 && temperature < 7500) {
		starcolour = Yellow;
	}
	else if(temperature > 7500 && temperature < 10000) {
		starcolour = Yellowwhite;
	}
	else if(temperature > 10000 && temperature < 30000) {
		starcolour = Bluewhite;
	}
	else{
		starcolour = Blue;
	};
	int i = 0;
	literal = colourenum_tofunc(starcolour);
	while(literal[i] != '\0'){
		colour[i] = literal[i];
		++i;
		};
	return colour;
};



const char* colourenum_tofunc(colour_enum insert_colour){
	switch(insert_colour)
	{
		case Blue:
			{
				return "deep blue";
				break;
			}
		case Bluewhite:
			{
				return "blue-white";
				break;
			}
		case White:
			{
				return "blue-white";
				break;
			}
		case Yellowwhite:
			{
				return "light blue-white ";
				break;
			}
		case Yellow:
			{
				return "white";
				break;
			}
		case Orange:
			{
				return "orange";
				break;
			}
		case Red:
			{
				return "red";
				break;
			}	
		default: return "red (M-Type)";
	}; 

};

double lum_calc(double temperature_input, double radius_meters){
	double lum_func;
	std::cout << "Using the star's radius in meters and the temperature in kelvin to determine the star's luminosity in watts\n";
	lum_func = 4 * PI * exponent(radius_meters, 2.0) * 5.67e-8 * exponent(temperature_input, 4.0);
	std::cout << "The brightness of this star is: " << lum_func << " watts\n";
	std::cout << "Our sun's brightness is : " << sun_lum << " watts\n";
	lum = lum_func;
	return lum;
};

double radiusCalc(double temperature, double luminosity){
	double Ls = exponent((luminosity / sun_lum), 0.5f) * exponent((temperature / sun_temp), 2.0f);
	return Ls * sun_temp;
};

double exponent(double input, double exp) {
	return expfunc(exp * ln(input, 25), 25);
};

double ln(double x, int terms){
	if(x <= 0) return -1e9;
	double z = (x - 1) / (x + 1);
	double z2 = z * z;
	double sum = 0.0;

	for(int n = 1; n <= terms; n+= 2){
		double term = (1.0 / n);
		for(int i = 0; i < n; ++i) term *= z;
		sum += term;
	};
	return 2 * sum;
};

double expfunc(double x, int terms){
	double result = 1.0;
	double term = 1.0;
	for(int i = 1; i <= terms; ++i){
		term *= x/i;
		result += term;
	};
	return result;  
};
