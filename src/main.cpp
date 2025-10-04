#include <iostream>
#include <fstream>

import LibUtility;
import UJImage;

using namespace std;

//functio to save Image as a PPM format
void saveImageAsPPM(const UJImage& image, const char* filename)
{
	ofstream file(filename);
	file << image.toPPM();
	file.close();
	cout << " Image saved as " << filename << endl;
}

//function to compare two existing objects
void compare(const UJImage& objImageLHS, const UJImage& objImageRHS){
    if(objImageLHS == objImageRHS){
        cout << "The images are similar" << endl;
    }else{
        cout << "The images are NOT similar" << endl;
    }
}

int main()
{
    UJImage objImage_1;
    UJImage objImage_2(450, 450, {250, 150, 50});

    // Comparison Operator
    compare(objImage_1, objImage_2);

    // Assignment Operator
    objImage_1 = objImage_2;
    // Comparison Operator
    compare(objImage_1, objImage_2);

    // [] Index Operator to mutate value at index using Row-major order 
	// Ref: https://en.wikipedia.org/wiki/Row-_and_column-major_order
	cout << objImage_1[9030].intRed << " " << objImage_1[9030].intGreen << endl;
    cout << objImage_1[13520].intRed << " " << objImage_1[13520].intGreen << endl;
    objImage_1(20, 30) = {1, 1, 1};
    objImage_1[9030] = {5, 5, 5};
    cout << objImage_1(20, 30).intRed << " " << objImage_1(20, 30).intGreen << endl;
    cout << objImage_1(30, 20).intRed << " " << objImage_1(30, 20).intGreen << endl;

     // Assignment Operator
    objImage_1 = objImage_2;
    // ++ (post increment) Operator
    // Comparison Operator, with a post decrement operator
    compare(objImage_1--, objImage_2);
    // Comparison Operator
    compare(objImage_1, objImage_2);
    // + Operator
    UJImage objImage_3 = objImage_1 + objImage_2;

    // << Insertion Operator
   // cout << objImage_3 << endl;
   //save the images
   saveImageAsPPM(objImage_3, "image.ppm");

    return SUCCESS;
}
