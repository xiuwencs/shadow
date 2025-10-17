#include <iostream>
#include <unistd.h>
#include <stdlib.h>
#include <malloc.h>
#include <vector>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <cstring>
#include <cstdint>

#define DICTIONARY_BYTES 122784
using namespace std;

extern unsigned long g_literals;
extern unsigned long g_spend;
extern unsigned long g_scan;
extern unsigned long g_pointer_len;
extern unsigned long g_pointer_count;
extern unsigned long g_match;
extern unsigned long long compress;
extern unsigned long long total;

typedef unsigned short state_t;

typedef struct{
    uint32_t literals_len;   // 4字节
    uint16_t pointers_cnt;   // 2字节
}MetaData;

typedef struct{
    int32_t pos;            // 4字节
    int32_t len;            // 4字节
}Pointer;

typedef struct
{
	unsigned char* pBuff;
	size_t size;
}MemBuf;

typedef struct
{
    unsigned char* pBuff;       // 8 bytes
    size_t size;             // 8 bytes
}m_buffer;

typedef struct _FSM{
    int *list;
    bool *accept;
}FSM;

inline int ScanByte(short state, unsigned char token, FSM *fsm){    // 基于传入的 state 和字符 token 查找下一个状态
    // 从 FSM 中获取下一个状态
    state = fsm->list[state * 256 + token];
    return state;  // 返回新的状态
};

int LoadText(char* dir, vector<m_buffer>& buff);

int Init(vector<m_buffer>& buff, char ** Txt, int* sizeArray);
void Performance();

uint8_t *LoadDictionary(const char *path, long long int &len);


void GetDictionaryState(short* DictionaryState, FSM* fsm,int len, uint8_t* DictionaryData);



