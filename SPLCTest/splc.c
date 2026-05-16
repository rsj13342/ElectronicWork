#include <windows.h>
#include <stdio.h>

// SPLCの仕様に合わせた定義（※実際のレジスタサイズ等に合わせて調整してください）
#define MAP_FILE_NAME "splc_mmf" // サンテックス指定のマッピングオブジェクト名
#define MEMORY_SIZE   2048       // 共有メモリのバッファサイズ

int main() {
    HANDLE hMapFile;
    LPVOID pBuf;

    // 1. 既存のメモリマッピングオブジェクトを開く
    hMapFile = OpenFileMappingA(
        FILE_MAP_ALL_ACCESS,   // 読み書きアクセス
        FALSE,                 // ハンドルは継承しない
        MAP_FILE_NAME          // SPLCが作成したマッピング名
    );

    if (hMapFile == NULL) {
        printf("Open Error!!");
        return 1;
    }

    // 2. ファイルのビューを自プロセスの仮想アドレス空間にマップする
    pBuf = MapViewOfFile(
        hMapFile,
        FILE_MAP_ALL_ACCESS,   // 読み書きアクセス
        0,
        0,
        MEMORY_SIZE
    );

    if (pBuf == NULL) {
        printf("Mapping Error!!");
        CloseHandle(hMapFile);
        return 1;
    }

    // 共有ビットレジスタへのデータ読み書き
    WORD* pValue = (WORD*)pBuf;
    printf("CB00 %04X\n",pValue[0]);
    printf("CB01 %04X\n",pValue[2]);
    printf("CB02 %04X\n",pValue[4]);

    // データ書き込み（例：0x0001を書き込む）
    if (pValue[6] == 0x001) {
    	pValue[6]=0x000;
    } else {
    	pValue[6]=0X001;
    }

    // 共有データレジスタへのデータ読み込み
    printf("CN00 %d\n",pValue[512]);
    printf("CN01 %d\n",pValue[514]);

    // 共有データレジスタへのデータ書き込み
    pValue[512]=(UINT)100;
    pValue[514]=(UINT)500;

    // 4. クリーンアップ
    UnmapViewOfFile(pBuf);
    CloseHandle(hMapFile);

    return 0;
}
