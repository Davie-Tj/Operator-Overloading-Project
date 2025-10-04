module;

export module LibUtility;

//expport block
export{
	
//record structure
struct PIXEL
{
	int intRed;
	int intGreen;
	int intBlue;
};

//aliases
using IMROW = PIXEL*;
using IMAGE = IMROW*;

//exit codes
 enum EXIT_CODES
{
	ERR_BOUNDS = -2,
    ERR_INDEX,
	SUCCESS
};

}