#ifndef INODE_H
#define INODE_H

#include "types.h"
#include "filesystem.h"
#include "sleeplock.h"
struct superblock
{
    uint32 magic;      // 校验数
    uint32 size;       // 大小
    uint32 nblocks;    // datablocks数量
    uint32 ninodes;    // inodes数量
    uint32 nlog;       // 日志数量
    uint32 logstart;   // 日志起始位置
    uint32 inodestart; // inode起始位置
    uint32 bmapstart;  // 位图起始位置
};

struct dinode // 存储在磁盘里的inode
{
    uint16 type; // 类型
    // uint16 major;          // 设备用
    // uint16 minor;          // 设备用
    uint16 nlink;              // 硬链接的数量
    uint32 size;               // 大小
    uint32 addrs[NDIRECT + 1]; // Data block addresses
};

struct dirent
{
    uint16 inum;
    char name[DIRSIZ];
};

#endif