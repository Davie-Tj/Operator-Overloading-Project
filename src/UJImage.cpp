module;

#include <cstdlib>
#include <iostream>
#include <string>
#include <sstream>

import LibUtility;

export module UJImage;

export class UJImage
{
    public:
	UJImage(); //default costructure
	UJImage(int intRows, int intCols, PIXEL recPixel); //constructor with parameters
	UJImage(const UJImage& objImage); // coppy constructor
	~UJImage(); //destructor
	//core functionality
	std::string toPPM() const;
	
	//accessors
	int getrows() const;
	int getcols()const;
	PIXEL getPixel(int ROW,int COL) const;
	
	//mutators
	void setcolor(int r,int c,PIXEL color);
	//defaults
	static constexpr int DEFAULT_ROWS = 200;
	static constexpr int DEFAULT_COLS = 200;
	static constexpr PIXEL DEFAUL_PIXEL = {0,0,0};
	
	//bounds
	static constexpr int MIN_SIZE = 0;
	static constexpr int MAX_SIZE = 10000;
	static constexpr int MIN_COLOR = 0;
	static constexpr int MAX_COLOR = 255;
	
	/*
	*operator overloading
	*/
	const UJImage& operator +(const UJImage& objRHS); 
	friend std::ostream& operator << (std::ostream& osLHS, const UJImage& objRHS); //left associative operator
	bool operator == (const UJImage& objRHS) const;
	PIXEL& operator () (int r,int c);
	const UJImage& operator -- ();
	const UJImage& operator = (const UJImage& objRHS);
	PIXEL& operator [] (int intindex);
	const PIXEL& operator[](int intIndex) const ;
	UJImage operator--(int);


	
	private:
	//utility functions
	void alloc(int ROWS, int COLS, PIXEL recPIXEL); //function to allocate memory for the imagesize
	void dealloc(); //function to deallocate memory
	void enforcebounds(int ROWS,int COLS, PIXEL recPIXEL);
	void clone(const UJImage& objIM);
	
	
	//satte variables
	int _intRows;
	int _intCols;
	IMAGE _UJImage;
};

//module definition

UJImage::UJImage() : UJImage(DEFAULT_ROWS,DEFAULT_COLS,DEFAUL_PIXEL) //constructor chaining
{
}

UJImage::UJImage(int intRows, int intCols, PIXEL recPixel)
{
	enforcebounds(intRows,intCols,recPixel); //check bounds before allocating memory 
	alloc(intRows,intCols,recPixel); //allocate memory
}

UJImage::~UJImage()
{
	dealloc(); //deallocate  memery
}

UJImage::UJImage(const UJImage& objIM)
{
	//allocate memory
	alloc(objIM._intRows,objIM._intCols,DEFAUL_PIXEL);
	//clone
	clone(objIM);
}

void UJImage::clone(const UJImage& objImage)
{
	for(int r =0; r < objImage._intRows; r++)
	{
		for(int c =0; c < objImage._intCols; c++)
		{
			_UJImage[r][c] = objImage._UJImage[r][c];
		}
	}
}

std::string UJImage::toPPM() const
{
	std::stringstream ssPPM;
	//image heading
	ssPPM << "P3" << std::endl
	      << _intCols << ' ' << _intRows << std::endl
		  << 255 << std::endl;
		  
	//image body
	for(int r =0; r < _intRows; r++)
	{
		for(int c =0; c < _intCols; c++)
		{
			ssPPM << _UJImage[r][c].intRed << ' '
			      << _UJImage[r][c].intGreen << ' '
				  << _UJImage[r][c].intBlue << ' ';
		}
		ssPPM << std::endl;
	}
	return ssPPM.str();
	
}




int UJImage::getrows() const
{
	return _intRows;
}

int UJImage::getcols() const
{
	return _intCols;
}

PIXEL UJImage::getPixel(int ROW,int COL) const
{
	return _UJImage[ROW][COL];
}

void UJImage::setcolor(int r,int c,PIXEL color)
{
	_UJImage[r][c] = color;
}



void UJImage::alloc(int ROWS, int COLS, PIXEL recPIXEL)
{
	//initialise state variables first
	_intRows = ROWS;
	_intCols = COLS;
	//allocate mem
	_UJImage = new IMROW[_intRows];
	
	for(int r = 0; r < _intRows; r++)
	{
		_UJImage[r] = new PIXEL[_intCols];
		for(int c =0; c < _intCols; c++)
		{
			//set the pixel color
			_UJImage[r][c] = recPIXEL;
		}
	}
}

void UJImage::dealloc()
{
	for(int r = 0; r < _intRows; r++)
	{
		delete[] _UJImage[r];
	}
	delete[] _UJImage;
}

void UJImage::enforcebounds(int ROWS,int COLS, PIXEL recPIXEL)
{
	if(ROWS < MIN_SIZE || ROWS > MAX_SIZE
	    || COLS < MIN_SIZE || COLS > MAX_SIZE
		|| recPIXEL.intRed < MIN_COLOR || recPIXEL.intRed > MAX_COLOR
		|| recPIXEL.intGreen < MIN_COLOR || recPIXEL.intGreen > MAX_COLOR
		|| recPIXEL.intBlue < MIN_COLOR || recPIXEL.intBlue > MAX_COLOR)
		{
			std::cout << " Invalid bounds, either Rows or Columns or Color is out of bounds" <<std::endl;
			exit(ERR_BOUNDS);
		}
		
}



const UJImage& UJImage::operator +(const UJImage& objRHS)
{
	//safety check, ensure dimensions match
	if(_intRows != objRHS._intRows || _intCols != objRHS._intCols)
	{
		std::cerr << "WARNING: Rows and Columns of the images must be the same" << std::endl;
		return *this;
	}
    for(int r =0; r < _intRows; r++)
	{
		for(int c =0; c < _intCols; c++)
		{
			_UJImage[r][c].intRed = (_UJImage[r][c].intRed + objRHS._UJImage[r][c].intRed) % 256;
			_UJImage[r][c].intGreen = (_UJImage[r][c].intGreen + objRHS._UJImage[r][c].intGreen) % 256;
			_UJImage[r][c].intBlue = (_UJImage[r][c].intBlue + objRHS._UJImage[r][c].intBlue) % 256;
		}		
	}
    return *this; //support operator chaining
}	


std::ostream& operator << (std::ostream& osLHS, const UJImage& objRHS) //left associative operator
{
	osLHS << objRHS.toPPM();
	return osLHS;
}


bool UJImage::operator == (const UJImage& objRHS) const
{
	for(int r =0; r < _intRows; r++)
	{
		for(int c =0; c < _intCols; c++)
		{
			if(_UJImage[r][c].intRed != objRHS._UJImage[r][c].intRed
			   || _UJImage[r][c].intGreen != objRHS._UJImage[r][c].intGreen
			   || _UJImage[r][c].intBlue != objRHS._UJImage[r][c].intBlue)
			   {
				   return false;
			   }
		}
	
	}
	return true;
}


PIXEL& UJImage::operator () (int r,int c)
{
	if(r < 0 || r >= _intRows || c < 0 || c >= _intCols)
	{
		std::cerr << "Pixel index out of bounds" << std::endl;
		return _UJImage[0][0];
	}
	return _UJImage[r][c];
}

const UJImage& UJImage::operator -- ()
{
	for(int r =0 ; r < _intRows; r++)
	{
		for(int c =0; c < _intCols; c++)
		{
			/*_UJImage[r][c].intRed --;
			if(_UJImage[r][c].intRed = 0)
				_UJImage[r][c].intRed = 255;
			_UJImage[r][c].intGreen --;
			if(_UJImage[r][c].intGreen = 0)
				_UJImage[r][c].intGreen = 255;
			_UJImage[r][c].intBlue --;
			if(_UJImage[r][c].intBlue = 0);
				_UJImage[r][c].intBlue =255;*/
				//decrement with wrap around
			_UJImage[r][c].intRed = (_UJImage[r][c].intRed - 1 + 256) % 256;
			_UJImage[r][c].intGreen = (_UJImage[r][c].intGreen - 1 + 256) % 256;
			_UJImage[r][c].intBlue = (_UJImage[r][c].intBlue - 1 + 256) % 256;
		}
	}
	return *this;
}

const UJImage& UJImage::operator = (const UJImage& objRHS)
{
	//check for self assingment
	if(this != & objRHS)
	{
		//destroy this array
		dealloc();
		//allocate new memory as big as the right hand sinde object
		alloc(objRHS.getrows(),objRHS.getcols(),DEFAUL_PIXEL);
		//clone, perform the deep copy
		clone(objRHS);
	}
	return *this; //support operator cahaining
}

PIXEL& UJImage::operator [] (int intIndex)
{
	if(intIndex < 0 || intIndex >= _intRows * _intCols)
	{
		std::cerr << "Indexing out of bounds" << std::endl;
		return _UJImage[0][0];
	}
	int intRow = intIndex / _intRows;
	int intCol = intIndex % _intCols;
	return _UJImage[intRow][intCol];
}

const PIXEL& UJImage::operator[](int intIndex) const {
    if (intIndex < 0 || intIndex >= _intRows * _intCols) {
        std::cerr << "Indexing out of bounds" << std::endl;
        return _UJImage[0][0];
    }
    int intRow = intIndex / _intCols;
    int intCol = intIndex % _intCols;
    return _UJImage[intRow][intCol];
}

UJImage UJImage::operator--(int) {
    UJImage temp;
	// Create a copy of the current state
	temp.alloc(_intRows,_intCols, DEFAUL_PIXEL);
	temp.clone(*this);
    --(*this);          // Use the prefix operator to decrement
    return temp;        // Return the copy (original state)
}


