#include "eraser.h"
#include <vector>
#include <fstream>

int g_scan = 0;
int g_match = 0;
unsigned int compress = 0; // 153608528;;//26872098; //153,608,528  //478998647
unsigned int total = 0;	   // 228422347;;//73385030; //228,422,347  //73385030 //1241229032
clock_t spend = 0;
int literal_num = 0;
int pointer_num = 0;
int pointer_len = 0;

extern int cntLiterals;
extern int cntDistacne;
extern int cntDictionary;
extern vector<int> dy_pointers_len;

int main(int argc,char **argv)
{
/*
	char *input = argv[1];
	const char *dict = argv[2];
    char *rule = argv[3];
    char *accept = argv[4];
    int set = atoi(argv[5]);
*/
	const char *input = argv[1];
	const char *dict = argv[2];
	const char *rule = argv[3];
	int set = atoi(argv[4]);
	if (set == 1)	//Alex
    {
        total = 69751252;
		compress = 24532179;
    }
    else if (set == 2) //Google
    {
        total = 226060405;
		compress = 22425600;
    }
    else if (set == 3)	//Covid
    {
        total = 809233535;
        compress = 315621376;
    }
	
	
	vector<m_buffer> mBuff;
	vector<PatternInfo> patList;
	int count = LoadText(input, mBuff);
	int len = 0;
	uint8_t *DictionaryData = LoadDictionary(dict, len);
	unsigned short *DictionaryState = new unsigned short[len];

	// FSM *fsm = readFromFile(rule, accept);

	DFA *dfa = new DFA;
	FILE *Pattern = fopen(rule, "r");
	dfa->get(Pattern);

	GetDictionaryState(DictionaryState, dfa, len, DictionaryData);
	TextInfo **Txt = new TextInfo *[count];
	int *ProcessSizeArray = new int[count];
	Init(mBuff, Txt, ProcessSizeArray, count);

	EraserCompressMatching(Txt, dfa, ProcessSizeArray, DictionaryState, count);
	
	getchar();
	Performance();

	// printf("Literals: %d\n", cntLiterals);
	// printf("Distance: %d\n", cntDistacne);
	// printf("Dictionary: %d\n", cntDictionary);


	std::ofstream outfile("length.txt");
	for(auto len:dy_pointers_len){
		outfile << len << " " ;
	}
	outfile.close();

	delete[] ProcessSizeArray;
	delete[] Txt;
	delete[] DictionaryState;
	return 0;
}