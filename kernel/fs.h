#ifndef FS_H
#define FS_H

#include"types.h"

#define MAXOPBLOCKS  10  // 单次写入最大的block数
#define LOGSIZE      (MAXOPBLOCKS*3)  // 磁盘日志区大小
#define NBUF         (MAXOPBLOCKS*3)  // 高速缓存大小
#define FSSIZE       1000  // img总数的blocks数 
#define MAXPATH      128   // 文件路径名最长长度

#define BSIZE 1024 //块大小 1024byte
struct superblock {
    uint32 magic;        // 校验数
    uint32 size;         // 大小
    uint32 nblocks;      // datablocks数量
    uint32 ninodes;      // inodes数量
    uint32 nlog;         // 日志数量
    uint32 logstart;     // 日志起始位置
    uint32 inodestart;   // inode起始位置
    uint32 bmapstart;    // 位图起始位置
};


#define FSMAGIC 0x10203040
//直接索引块数量
#define NDIRECT 11
//一级索引块最大数量
#define NINDIRECT (BSIZE / sizeof(uint32))
#define NDINDIRECT (NDIRECT*NDIRECT)
#define MAXFILE (NDIRECT + NINDIRECT+NDINDIRECT)

#define T_DIR     1   // Directory
#define T_FILE    2   // File
#define T_DEVICE  3   // Device

struct dinode { //存储在磁盘里的inode
    uint16 type;           // 类型
    // uint16 major;          // 设备用
    // uint16 minor;          // 设备用
    uint16 nlink;          // 硬链接的数量
    uint32 size;            // 大小
    uint32 addrs[NDIRECT+1];   // Data block addresses
};
//一个block放多少inodes
#define IPB           (BSIZE / sizeof(struct dinode)) 

//根据inode编号和superblock获取inode所在哪个块 
#define IBLOCK(i, sb)     ((i) / IPB + sb.inodestart)

#define DIRSIZ 14

struct dirent {
  uint16 inum;
  char name[DIRSIZ];
};

#endif