#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#include "kernel/types.h"
#include "kernel/fs.h"

// 需要存储的inode总数
#define NINODES 200
// fs.img
int fsfd;
// superblock
struct superblock sb;

// 从fs.omg读第sec个block
void rsect(uint32 sec, void *buf)
{
    if (lseek(fsfd, sec * BSIZE, 0) != sec * BSIZE)
        exit(1);
    if (read(fsfd, buf, BSIZE) != BSIZE)
        exit(1);
}

// 向fs.img中第sec个block上写入buf
void wsect(uint32 sec, void *buf)
{
    if (lseek(fsfd, sec * BSIZE, 0) != sec * BSIZE)
        exit(1);
    if (write(fsfd, buf, BSIZE) != BSIZE)
        exit(1);
}

// 向fs.img写inode
void winode(uint32 inodenum, struct dinode *din)
{
    char buf[BSIZE];
    uint32 blocknum = IBLOCK(inodenum, sb);
    memset(buf, 0, sizeof(buf));
    rsect(blocknum, buf);
    struct dinode *dinode_p = (struct dinode *)buf + (inodenum % IPB);
    *dinode_p = *din;
    wsect(blocknum, buf);
}

// 从fs.img读inode
void rinode(uint32 inodenum, struct dinode *din)
{
    char buf[BSIZE];
    uint32 blocknum = IBLOCK(inodenum, sb);
    memset(buf, 0, sizeof(buf));
    rsect(blocknum, buf);
    struct dinode *dinode_p = (struct dinode *)buf + (inodenum % IPB);
    *din = *dinode_p;
}

uint32 freeinode = 1; // inode编号

// inode初始化
uint32 ialloc(uint16 type)
{
    uint32 inodenum = freeinode++;
    struct dinode din;
    memset(&din, 0, sizeof(din));
    din.type = type;
    din.nlink = 1;
    din.size = 0;
    winode(inodenum, &din);
    return inodenum;
}
#define min(a, b) ((a) < (b) ? (a) : (b))
uint32 freeblock;
// 将大小为sz的字符串p 写入inode中并保存在fs.img
void iappend(uint32 inodenum, void *xp, int sz)
{
    char buf[BSIZE];
    char *p = xp;
    uint32 off, sz1;
    // 获取inode当前已经写好的内容，设置起始位置
    struct dinode din;
    rinode(inodenum, &din);
    off = din.size;

    // din.addrs[NDIRECT]      //一级索引
    uint32 indirect2[NDINDIRECT]; // 二级索引
    uint32 indirect3[NDINDIRECT]; // 三级索引
    // 每次最多写一个block，知道sz耗尽
    while (sz > 0)
    {
        // 当前索引值
        uint32 blocknum = off / BSIZE;
        // 找到第x个block进行书写
        uint32 x;
        if (blocknum < NDIRECT)
        {
            uint32 l1 = blocknum;
            if (din.addrs[l1] == 0)
                din.addrs[l1] = freeblock++;
            x = din.addrs[l1];
        }
        else if (blocknum < NDIRECT + NDINDIRECT)
        {

            uint32 l1 = NDIRECT;
            if (din.addrs[l1] == 0)
                din.addrs[l1] = freeblock++;
            rsect(din.addrs[l1], (char *)indirect2);

            uint32 l2 = blocknum - NDIRECT;
            if (indirect2[l2] == 0)
            {
                indirect2[l2] = freeblock++;
                wsect(din.addrs[l1], (char *)indirect2);
            }
            x = indirect2[l2];
        }
        else
        {

            uint32 l1 = NDIRECT + 1;
            if (din.addrs[l1] == 0)
                din.addrs[l1] = freeblock++;
            rsect(din.addrs[l1], (char *)indirect2);

            uint32 l2 = (blocknum - NDIRECT - NDINDIRECT) / NDIRECT;
            if (indirect2[l2] == 0)
            {
                indirect2[l2] = freeblock++;
                wsect(din.addrs[l1], (char *)indirect2);
            }
            rsect(indirect2[l2], (char *)indirect3);

            uint32 l3 = (blocknum - NDIRECT - NDINDIRECT) % NDIRECT;
            if (indirect3[l3] == 0)
            {
                indirect3[l3] = freeblock++;
                wsect(indirect2[l2], (char *)indirect3);
            }
            x = indirect3[l3];
        }
        // 一个block足够写sz大小的，写sz。反之先填满一个block
        sz1 = min(sz, (blocknum + 1) * BSIZE - off);
        rsect(x, buf);
        uint32 newbuf = off - (blocknum * BSIZE);
        memcpy(buf + newbuf, p, sz1);
        wsect(x, buf);
        sz -= sz1;
        off += sz1;
        p += sz1;
    }
    // 最后获取size大小才能写入inode
    din.size = off;
    winode(inodenum, &din);
}
int main(int argc, char *argv[])
{
    char buf[BSIZE];
    if (argc < 2)
        exit(1);

    if ((fsfd = open(argv[1], O_RDWR | O_CREAT | O_TRUNC, 0666)) < 0)
        exit(1);
    // inode需要的blocks数
    int ninodeblocks = (NINODES + IPB - 1) / IPB;
    // 日志区需要的blocks数
    int nlog = LOGSIZE;
    // 位图块需要的blocks数
    int nbitmap = FSSIZE / (BSIZE * 8) + 1;
    // bootblock | superblock | logs | inodes | bitmaps 结构
    int nmeta = 1 + 1 + nlog + ninodeblocks + nbitmap;
    freeblock = nmeta;
    // 数据块
    int nblocks = FSSIZE - nmeta;

    // 格式化fs.img
    memset(buf, 0, sizeof(buf));
    for (int i = 0; i < FSSIZE; i++)
        wsect(i, buf);

    // bootblock在qemu环境下不需要写

    // 填写superblock
    sb.magic = FSMAGIC;
    sb.size = FSSIZE;
    sb.nblocks = nblocks;
    sb.ninodes = NINODES;
    sb.nlog = nlog;
    sb.logstart = 2;
    sb.inodestart = 2 + nlog;
    sb.bmapstart = 2 + nlog + ninodeblocks;
    memmove(buf, &sb, sizeof(sb));
    wsect(1, buf);

    // 目录占一个inode
    uint32 rootinode = ialloc(T_DIR);
    struct dirent de;
    // 写入当前目录和父亲目录
    memset(&de, 0, sizeof(de));
    de.inum = rootinode;
    strcpy(de.name, ".");
    iappend(rootinode, &de, sizeof(de));
    memset(&de, 0, sizeof(de));
    de.inum = rootinode;
    strcpy(de.name, "..");
    iappend(rootinode, &de, sizeof(de));
    // 写入user文件夹下的file
    for (int i = 2; i < argc; i++)
    {
        char *shortname = argv[i];
        if (strncmp(argv[i], "user/", 5) == 0)
            shortname += 5;
        if (shortname[0] == '_')
            shortname++;
        int fd;
        if ((fd = open(argv[i], 0)) < 0)
            exit(1);

        memset(&de, 0, sizeof(de));
        de.inum = ialloc(T_FILE);
        strncpy(de.name, shortname, DIRSIZ);
        iappend(rootinode, &de, sizeof(de));
        int size;
        while ((size = read(fd, buf, sizeof(buf))) > 0)
            iappend(de.inum, buf, size);
        close(fd);
    }
    struct dinode din;
    rinode(rootinode, &din);
    din.size = ((din.size + BSIZE - 1) / BSIZE) * BSIZE;
    winode(rootinode, &din);
    // 填写bitmap
    memset(buf, 0, sizeof(buf));
    for (int i = 0; i < freeblock; i++)
    {
        buf[i / 8] = buf[i / 8] | (1 << (i % 8));
    }
    wsect(sb.bmapstart, buf);
}
