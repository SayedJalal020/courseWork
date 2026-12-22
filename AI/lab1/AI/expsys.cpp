#include <fstream>
#include <sstream>
#include <iostream>
#include <cstdlib>
#include <string>

using namespace std;
string type[100];

/*
*	Function that reads data from a CSV into a 2-D array.
*/
template <size_t rows, size_t cols>
void readCSV(double(&array)[rows][cols], char* filename) {
	std::ifstream file(filename);

	for (size_t row = 0; row < rows; ++row)
	{
		std::string line;
		std::getline(file, line);

		if (!file.good())
			break;

		std::stringstream iss(line);

		for (size_t col = 0; col < cols; ++col)
		{
			std::string val;
			std::getline(iss, val, ',');

			std::stringstream convertor(val);
			convertor >> array[row][col];
		}
	}
}

/*
*	Function that displays data values
*/
template <size_t rows, size_t cols>
void displayValues(double(&array)[rows][cols]) {
    int i=0;
	for (int row = 0; row < rows; ++row)
	{
		for (int col = 0; col < cols; col++) {
			std::cout << array[row][col] << "   ";
		}
        cout<<type[i];
        i++;
		std::cout << std::endl;
	}
}


int main(int argc, char* argv[])
{
	// Your code here
	// Use readCSV to create data array
	// displayValues
	// for loop which classifies each element in array using if statement
	// compare predicted class with groundtruth.


    const int numSamples = 100;
    const int numCols = 2; // petal length and label
    double data[numSamples][numCols];
    // Read CSV
    readCSV(data, argv[1]);


    // Predict labels using rule
    int correct = 0;
    for (int i = 0; i < numSamples; ++i) {
        double petalLength = data[i][0];
        int groundTruth = static_cast<int>(data[i][1]);
        int predictedLabel;

        if (petalLength > 1.45)
        {
            predictedLabel = 2;  // Iris Virginica
            type[i] = "Iris Virginica";

        }
        else
        {
             predictedLabel = 1;  // Iris Versicolour
             type[i] = "Iris Versicolour";
        }

        if (predictedLabel == groundTruth) {
            ++correct;
        }
    }

    //display values
    displayValues(data);
    cout<<endl<<endl;



    // percent correct
    double percentCorrect = (correct / static_cast<double>(numSamples)) * 100.0;
    std::cout << "Percent Correct: " << percentCorrect << "%" << std::endl;

	return 0;
}




