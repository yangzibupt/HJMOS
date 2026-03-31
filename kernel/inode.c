#include "inode.h"

struct
{
    spinlock_t lock;
    struct inode inode[NINODE];
} itable;

// 根据设备号和inum找到itable对应的inode，找不到就创建
static struct inode *iget(uint32 dev, uint32 inum)
{
    acquire_lock(&itable.lock);
    struct inode *freei = 0; // 第一个空闲inode
    struct inode *ip;
    for (int i = 0; i < NINODE; i++)
    {
        ip = &itable.inode[i];
        if (ip->ref > 0 &&ip->dev = dev && ip->inum == inum)
        {
            ip->ref++;
            release_lock(&itable.lock);
            return ip;
        }
        if (freei == 0 && ip->ref == 0)
            freei = ip;
    }
    if (freei == 0)
        return 0;
    ip = freei;
    ip->dev = dev;
    ip->inum = inum;
    ip->ref = 1;
    ip->valid = 0;
    release_lock(&itable.lock);
    return ip;
}

// 下一级地址
static char *skipelem(char *path, char *name)
{
    char *s;
    int len;

    while (*path == '/')
        path++;
    if (*path == 0)
        return 0;
    s = path;
    while (*path != '/' && *path != 0)
        path++;
    len = path - s;
    if (len >= DIRSIZ)
        memmove(name, s, DIRSIZ);
    else
    {
        memmove(name, s, len);
        name[len] = 0;
    }
    while (*path == '/')
        path++;
    return path;
}

// 读取inode并锁住
void ilock(struct inode *ip)
{
    acquire_sleeplock(&ip->lock);
    if (ip->valid == 0)
    {
        struct buf *b = bread(ip->dev, )
    }
}
struct inode *namex(char *path, int nameiparent, char *name)
{
    struct inode *ip, *next;

    if (*path == '/')
        ip = iget(1, 1);

    else
    {
        acquire_lock(&itable.lock);
        ip = myproc()->cwd;
        ip->refcnt++;
        release_lock(&itable.lock);
    }
    while ((path = skipelem(path, name)) != 0)
    {
        if ()
    }
}