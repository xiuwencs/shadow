#include <iostream>
#include "utils.h"
#include <string>
#include <sys/time.h>
#include <fstream>
#include <sstream> 
#include <algorithm>

using namespace std;

int maxLen = 512;	//320000000
// int maxLen = 320000000;	//
long long int Dictlen = 0;

FSM *readFromFile(char *tableFile, char *acceptFile)
{
    vector<int> acceptVec;
    ifstream in_ac;
    in_ac.open(acceptFile);
    if (in_ac.is_open())
    {
        while (in_ac)
        {
            int temp_ac;
            in_ac >> temp_ac;
            acceptVec.push_back(temp_ac);
        }
        in_ac.close();
    }
    // printf("acceptVec size = %d\n",acceptVec.size());
    vector<int> vecTable;
    ifstream in_table;
    in_table.open(tableFile);
    if (in_table.is_open())
    {
        string line;
        while (!in_table.eof())
        {
            getline(in_table, line);
            // cout << line << endl;
            if (in_table.fail())
                break;
            if (line.size() > 2)
            {
                stringstream stream(line);
                int count = 0;
                while (stream)
                {
                    int temp_n;
                    stream >> temp_n;
                    if (count < 256)
                    {
                        vecTable.push_back(temp_n);
                    }
                    count++;
                }
                // cout << count << endl;
            }
        }
    }
    int *list_ = new int[(int)vecTable.size()];
    bool *accept_ = new bool[(int)vecTable.size() / 256];
    for (int i = 0; i < (int)vecTable.size() / 256; i++)
    {
        accept_[i] = false;
    }
    for (int i = 0; i < vecTable.size(); i++)
    {
        list_[i] = vecTable[i];
        // cout << vecTable[i] << endl;
    }
    for (auto it = acceptVec.begin(); it != acceptVec.end(); it++)
    {
        accept_[*it] = true;
    }
    FSM *fsm = new FSM;
    fsm->list = list_;

    fsm->accept = accept_;

    return fsm;
}
 
short SkipDistance(int point_len,              // pointers长度
                    int ref_pos,           // 所引用的下标
                    FSM* fsm,
                    short state,             // pointer前一个位置状态  
                    short* states,           // 状态数组指针 
                    unsigned char* text,     // 文本数据
                    int text_pos)               // 文本位置
{
    short* offset = states - (text_pos - ref_pos) - 1;    // 计算偏移量 dist = text_pos - ref_pos
    
    if(ref_pos == 0){
        // printf("没发现吧！这有可能是bug! ");
        *offset = 0;
    } 

    for (int pos_ = 0; pos_ < point_len; ++pos_, ++states, ++offset, ++text_pos)
    {
        // 检查当前状态是否与偏移位置的状态匹配
        if (state == *offset)
        {
            if(point_len > text_pos - ref_pos){  // 重叠状态需要拷贝，也只用拷贝重叠区域
                for (int i = 0; i < point_len - (text_pos - ref_pos) -pos_; i++) {  // 我return的是基于offset,凭什么让我拷贝整个指针长度
                    states[i] = offset[i + 1];
                }
            }
#ifdef VERBOSE
            // 检查是否有接受状态
            for (int i = 0; i < point_len - pos_; ++i)
            {
                short cur_state = offset[i + 1];
                 if (fsm->accept[cur_state] == true) {
                    ::g_match++;
                }

            }
            // 更新统计信息
            g_pointer_len += point_len;
            g_pointer_count++;
#endif
            // printf("我看这里return的多不多！");
            return offset[point_len - pos_];
        }
        else
        {
            // 如果状态不匹配，使用未压缩字符更新状态
            state = ScanByte(state, text[text_pos], fsm);   //加一个text参数
#ifdef VERBOSE
            g_literals++;
            g_scan++;
            // 检查是否为接受状态
             if (fsm->accept[state] == true) {
                ::g_match++;
            }
#endif
            *states = state;  // 填这玩意干嘛，当前是pointer,又没有人会引用你！但是万一pointer全走ScanByte呢？
        }
    }
    // printf("还能走到这里来？");
    return state;
}
short SkipDictionary(int ponit_len,           // pointers长度
                 int ref_pos,              // 引用位置
                 FSM* fsm,
                 short state,             // 当前状态
                 short* stateArrayBase,  // 字典状态数组
                 short* states,         // 状态数组
                 unsigned char* text,   // literals数组
                 int text_pos)          // literals位置
{
    ref_pos = 0 - (ref_pos + 1);        //还原dist真实值  有可能是ref_pos = 0

    short *offset = stateArrayBase + ref_pos -1;

    if(ref_pos == 0){  // 所引用位置是动态字典开头，所以前一个位置状态为0
        *offset = 0;
    }

    // if(ref_pos < 0){printf("Bro,你想上天？");};

    for (int pos_ = 0; pos_ < ponit_len; ++pos_, ++states, ++offset, ++text_pos)
    {
        // 检查当前状态是否与偏移位置的状态匹配
        if (state == *offset)
        {
#ifdef VERBOSE
            // 检查是否有接受状态
            for (int i = 0; i < ponit_len - pos_; ++i)
            {
                short cur_state = offset[i+1];
                if (fsm->accept[cur_state] == true) {
                    ::g_match++;
                }
            }
            // 更新统计信息
            g_pointer_len += ponit_len;
            g_pointer_count++;
            // cout << "pointer count: " << g_pointer_count << " pointer len: " << g_pointer_len << endl;
#endif
            // 返回最后一个复制的状态（即最后一个被复制的状态）
            return offset[ponit_len - pos_];
        }
        else
        {
            // 如果状态不匹配，使用未压缩字符更新状态
            state = ScanByte(state, text[text_pos], fsm);  

#ifdef VERBOSE
            g_literals++;
            g_scan++;
            // 检查是否为接受状态
            if (fsm->accept[state] == true) {
                ::g_match++;
                // cout << "[SkipDictionary_ScanByte:]Match at " << cur_position << ": " << state << endl;
            }
#endif
            *states = state;    // 填这玩意干嘛，当前是pointer,又没有人会引用你！但是万一pointer全走ScanByte呢？
        }
    }
    return state;
}

int readFileName(const char* path, vector<string>& name)
{
    // 检查传入路径是否为有效指针
    if (path == nullptr) {
        // cerr << "Error: NULL path provided" << endl;
        return -1;
    }
    struct stat statbuf;
    
    // 检查路径是否有效
    if (stat(path, &statbuf) != 0 || !S_ISDIR(statbuf.st_mode)) {
        // cerr << "Error: Invalid directory path: " << path << endl;
        return -1;
    }
    string szDir = path;
    DIR* pDir = opendir(szDir.c_str());
    
    // 检查目录是否成功打开
    if (pDir == NULL) {
        // cerr << "Error: Unable to open directory: " << szDir << endl;
        return -1;
    }
    struct dirent* entry;
    while ((entry = readdir(pDir)) != NULL) {
        string s = szDir;
        // 跳过 "." 和 ".."
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;
        s += "/";
        s += entry->d_name;
        name.push_back(s);
    }
    closedir(pDir); // 关闭目录
    return 0;
}

int main(int argc, char **argv)
{

    const char *_input = argv[1];     
    const char *_meta = argv[2];  
    const char *dict = argv[3];    
    char *rule = argv[4];
    char *accept = argv[5];
    int set = atoi(argv[6]);
    int rounds = atoi(argv[7]);

    if (set == 1)	// Alexa
    {
        total = 73385030;
        compress = 12397003;
    }
    else if (set == 2) // Google
    {
        total = 226060405;
        compress = 53840635;
    }
    else if (set == 3) // Enwik
    {
        total = 100000000;
        compress = 25742001;
    }
    else if (set == 4) // COVID-19
    {
        total = 113096550;
        compress = 7364753;
    }
    else if (set == 5) // Malicious
    {
        total = 152429387;
        compress = 24068963;
    }
    else if (set == 6) // demo
    {
        total = 18; //2abccd11abccdabccd
        compress = 10;
    }

    FSM *fsm = readFromFile(rule, accept);

    vector<MemBuf> contents;
    vector<MemBuf> metaInput;

    // cout <<  "sizeof(MemBuf)" <<sizeof(MemBuf) << endl; 16

    uint8_t *DictionaryData = LoadDictionary(dict, Dictlen);
    if (DictionaryData == nullptr) {
        printf("Error: Failed to load dictionary file %s\n", dict);
        return -1;
    }
    // cout << "DictionaryData size: " << Dictlen << endl;

    short *DictionaryState = new short[Dictlen+1];
    memset(DictionaryState, 0, Dictlen * sizeof(short));
    GetDictionaryState(DictionaryState, fsm, Dictlen, DictionaryData);


    vector<string> InputName;
    vector<string> MetaName;

    readFileName(_input, InputName);        // 完全解压不包含压缩数据       InputName.size()代表输入文件的个数

    readFileName(_meta, MetaName);          // 新的metadata结构

    //排序
    std::sort(InputName.begin(), InputName.end());
    std::sort(MetaName.begin(), MetaName.end());

    for (int i = 0; i < InputName.size(); i++)
    {
        //将完全解压后数据读取在contents动态数组中
        int read = 0;
        struct stat statbuf;
        string input = InputName[i];
        stat(input.c_str(), &statbuf);
        unsigned char *pBuf = (unsigned char *)malloc(statbuf.st_size);
        FILE *hFile = fopen(input.c_str(), "rb");
        read = fread(pBuf, statbuf.st_size, 1, hFile);
        contents.push_back({pBuf, static_cast<size_t>(statbuf.st_size)});
        

        //将metadata数据读取到metaInput动态数组中
        string metaFile = MetaName[i];
        stat(metaFile.c_str(), &statbuf);
        unsigned char *pBuf1 = (unsigned char *)malloc(statbuf.st_size);
        hFile = fopen(metaFile.c_str(), "rb");
        read = fread(pBuf1, statbuf.st_size, 1, hFile);
        fclose(hFile);
        metaInput.push_back({pBuf1, static_cast<size_t>(statbuf.st_size)});
    }

    short *stateArray = new short[maxLen]; // store state 320000000
    // 初始化stateArray
    memset(stateArray, 0, maxLen * sizeof(short));

    int count = contents.size();
    // cout << "count: " << count << endl;
    int *metaSize = new int[count];
    for (int i = 0; i < count; i++)
        metaSize[i] = metaInput[i].size; // sizeof(MetaData) + sizeof(Pointer) = 12

    short state = 0;    // 状态初始化
    
    struct timeval tv;
    gettimeofday(&tv,NULL);
    long start = tv.tv_sec*1000 + tv.tv_usec/1000;

    for(int r=0; r<rounds; r++)
    {
        for (int i = 0; i < count; i++)
        {
            unsigned char *text_Array = contents[i].pBuff;    // text指针指向完全解压缩数据
            MetaData *meta = (MetaData*)metaInput[i].pBuff;        //meta指针指向meta数据
            short *states = stateArray;   // 状态数组
            int text_pos = 0;

            state = 0;

            // Update metaSize initialization to store byte count
            metaSize[i] = metaInput[i].size;  // Previously: metaInput[i].size / sizeof(MetaData)

            // Refactored loop to process variable-sized meta blocks
            char *metaEnd = (char *)meta + metaSize[i];
            char *metaPtr = (char *)meta;

            while (metaPtr < metaEnd) {
                MetaData *metaHeader = (MetaData *)metaPtr;
                int lite_len = metaHeader->literals_len;
                int poin_cnt = metaHeader->pointers_cnt;

                metaPtr += sizeof(MetaData); // 取完结构信息就移动

                // Process literals
                for (int k = 0; k < lite_len; k++) {
                    state = ScanByte(state, text_Array[text_pos], fsm);
#ifdef VERBOSE
                    g_literals++;
                    g_scan++;
                     if (fsm->accept[state] == true) {
                        ::g_match++;
                        // cout << "[SkipDictionary_ScanByte:]Match at " << cur_position << ": " << state << endl;
                    }
#endif
                    *states = state;
                    states++;
                    text_pos++;
                }

                // Process pointers
                for (int k = 0; k < poin_cnt; ++k) {
                    Pointer *meta_ptr = (Pointer *)metaPtr;
                    int ori_pos = meta_ptr->pos;
                    int len = meta_ptr->len;

                    metaPtr += sizeof(Pointer); // 取完结构信息就移动

                    short ret_state = 0;

                    if (ori_pos >= 0) {
                        //Dynamic pointer
                        ret_state = SkipDistance(len, ori_pos, fsm, state , states, text_Array, text_pos);         
                    } else {
                        // Static pointer
                        ret_state = SkipDictionary(len, ori_pos, fsm, state, DictionaryState, states, text_Array, text_pos); 
                    }
                    state = ret_state;  // 下一个literals的前一个状态
                    states += len; 
                    *(states - 1) = state; // 保证最后一个pointer位置状态正确 
                    text_pos += len; 
                }
            }
        }
    }
    gettimeofday(&tv,NULL);
    long end = tv.tv_sec*1000 + tv.tv_usec/1000;
    g_spend = end - start;
	// getchar();
    
    printf("state = %d\n", state);
    printf("time:%ld ms\n", g_spend/rounds);
    printf("matched:%ld\n", g_match/rounds);
    printf("scan:%ld\n", g_scan/rounds);

    delete[] fsm->accept;
    delete[] fsm->list;
    delete[] stateArray;
    delete fsm;
    delete [] metaSize;

    for (int i = 0; i < contents.size(); i++)
    {
        delete contents[i].pBuff;
        delete metaInput[i].pBuff;
    }
    return 0;
}
