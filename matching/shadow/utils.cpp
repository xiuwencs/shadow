#include "utils.h"

#include <sys/time.h>
#include <dirent.h>
#include <fstream>
#include <sstream>
#include <iomanip>
#define sSIZE 3200000

// extern unsigned long g_scan;
// extern clock_t spend;
// extern unsigned int g_match;
// extern unsigned long long compress;
// extern unsigned long long total;

// extern int literal_num;

unsigned long g_spend = 0;
unsigned long g_literals = 0;
unsigned long g_pointer_len = 0;
unsigned long g_pointer_count = 0;
unsigned long g_scan = 0;
unsigned long g_match = 0;
unsigned long long total = 0;
unsigned long long compress = 0;


/*void GetDictionaryState(short *DictionaryState, DFA *dfa)
{
	const unsigned char *byte = kBrotliDictionaryData;
	state_t start_state = 0;
	for (int i = 0; i < DICTIONARY_BYTES; i++)
	{
		state_t cur_state = dfa->get_next_state(start_state, *byte);
		*DictionaryState = cur_state;
		start_state = cur_state;
		byte++;
		DictionaryState++;
	}
}*/

// void printPerformance(int rounds)
// {
// 	printf("time:%ld ms\n", spend/=rounds);
// 	printf("matched:%ld\n", g_match/=rounds);
// 	printf("scan:%ld\n", g_scan/=rounds);
// 	printf("total:%lld\n", total);
// 	printf("skipped ratio: %.2f%%\n", 100 * (1.0 - (g_scan * 1.0 / total)));
// 	printf("throughput %.2f mbps\n", (compress * 8) / (double)(spend) / 1000);
// 	printf("literals: %ld\n", literal_num/=rounds);
// 	printf("pointer ratio: %.2f%%\n", 100 * (1.0 - (literal_num * 1.0 / total)));
// 	//printf("average pointer length = %.2f\n", (g_pointer_len * 1.0) / g_pointer_count);
// }


extern int maxLen;

int LoadText(char *path, vector<m_buffer> &buff) {
    struct stat statbuf;
    char szDir[512] = {0};
    strcpy(szDir, path);
    DIR *pDir = opendir(szDir);
    if (pDir == NULL) {
        perror("Error opening directory");
        return -1;
    }

    struct dirent *entry;
    char szFile[512];

    int index = 0;
    while ((entry = readdir(pDir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;
        sprintf(szFile, "%s/%s", szDir, entry->d_name);
        if (stat(szFile, &statbuf) != 0) {
            perror("Error getting file stats");
            continue;
        }

        unsigned char *pBuf = (unsigned char *)malloc(statbuf.st_size);
        if (pBuf == NULL) {
            perror("Memory allocation error");
            closedir(pDir);
            return -1;
        }

        FILE *hFile = fopen(szFile, "r");
        if (hFile == NULL) {
            printf("Open file %s error\n", entry->d_name);
            free(pBuf);
            continue;
        }

        size_t itemsRead = fread(pBuf, statbuf.st_size, 1, hFile);
        if (itemsRead != 1) {
            perror("Error reading file");
            fclose(hFile);
            free(pBuf);
            continue;
        }

        fclose(hFile);
        buff.push_back({pBuf, static_cast<size_t>(statbuf.st_size)});
        if (statbuf.st_size > maxLen) maxLen = statbuf.st_size;
    }

    closedir(pDir);
    return buff.size();
}


uint8_t *LoadDictionary(const char *path, long long int &len) // read dictionary
{
	unsigned long dwRead = 0;
	struct stat statbuf;
	char fineName[256] = {0};
	strcpy(fineName, path);
	
	if (stat(fineName, &statbuf) != 0) {
		printf("Error: Cannot stat dictionary file %s\n", fineName);
		len = 0;
		return nullptr;
	}
	
	unsigned char *pBuf = new unsigned char[statbuf.st_size];
	FILE *hFile = fopen(fineName, "rb");  // 使用二进制模式
	if (hFile == NULL) {
		printf("Error: Cannot open dictionary file %s\n", fineName);
		delete[] pBuf;
		len = 0;
		return nullptr;
	}
	
	size_t bytesRead = fread(pBuf, 1, statbuf.st_size, hFile);
	if (bytesRead != statbuf.st_size) {
		printf("Error: Failed to read dictionary file %s (read %zu of %ld bytes)\n", 
		       fineName, bytesRead, statbuf.st_size);
		delete[] pBuf;
		fclose(hFile);
		len = 0;
		return nullptr;
	}
	
	len = statbuf.st_size;
	fclose(hFile);
	return pBuf;
}

int Init(vector<m_buffer> &buff, char **Txt, int *sizeArray)	// 格式化缓冲区文件
{
	int size = buff.size();
	for (int i = 0; i < size; i++)
	{
		Txt[i] = (char *)buff[i].pBuff;		// 将原来文件经过4字节分组后的内容存入Txt
		sizeArray[i] = buff[i].size;   	// size of token(相当于看下有多少个这种结构体类型方便后续遍历)
	}
	return 0;
}

void GetDictionaryState(short *DictionaryState, FSM *fsm, int len, uint8_t *DictionaryDate)
{
	uint8_t *byte = DictionaryDate;
	short prev_state = 0;
	for (int i = 0; i < len; i++)
	{
		short cur_state = fsm->list[prev_state*256 + *byte];
		*DictionaryState = cur_state;
		prev_state = cur_state;
		byte++;
		DictionaryState++;
	}
}

