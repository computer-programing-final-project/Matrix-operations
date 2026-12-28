#include <iostream>
#include <string>
#include <cmath>
#include <utility> 
#include <exception>
#include "Complex.h"
#include "Matrix.h"      
#include "validation.h"  
#include "LinAlg.h"      

using namespace std;
 int main()
 {
	 printErrorAndExit();//output: ERROR and exit the program
	 cout << rowsEqualColoms(6, 6) << endl;//output: 1
	 cout << rowsEqualColoms(4, 5) << endl;//output: ERROR and exit the program
	 cout << rowsEqualColoms(3, 3) << endl;//output: 1
	 cout << dimEqualdim(4, 5, 4, 5) << endl;//output: 1
	 cout << dimEqualdim(4, 3, 2, 5) << endl;//output: ERROR and exit the program
	 cout << dimEqualdim(5, 3, 5, 3) << endl;//output: 1
	 cout << validatePower(4) << endl;//output: 1
	 cout << validatePower(-3) << endl;//output: ERROR and exit the program
	 cout << validatePower(2) << endl;//output: 1
    
 }
