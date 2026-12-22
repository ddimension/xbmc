/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

/* Emscripten's C library answers shutdown() with an error instead of passing it on. Threads that
 * wait in recv() would then not notice that their connection gets closed. */
__attribute__((import_module("tv"), import_name("shutdown"))) int tv_shutdown(int fd, int how);

int __syscall_shutdown(int fd, int how, int a, int b, int c, int d)
{
  return tv_shutdown(fd, how);
}

/* The C library asks the kernel over netlink, which the host does not have. WebRTC needs the
 * local address for its candidates, so report the one the host knows as the only interface. */

#include <ifaddrs.h>
#include <net/if.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <string.h>

__attribute__((import_module("tv"), import_name("local_ipv4"))) unsigned tv_local_ipv4(void);

struct entry
{
  struct ifaddrs ifa;
  struct sockaddr_in addr;
  struct sockaddr_in mask;
};

int getifaddrs(struct ifaddrs** out)
{
  const unsigned ip = tv_local_ipv4(); /* network byte order, 0 if unknown */
  *out = NULL;
  if (!ip)
    return 0;
  struct entry* e = calloc(1, sizeof(*e));
  if (!e)
    return -1;
  e->addr.sin_family = e->mask.sin_family = AF_INET;
  e->addr.sin_addr.s_addr = ip;
  e->mask.sin_addr.s_addr = htonl(0xffffff00);
  e->ifa.ifa_name = "eth0";
  e->ifa.ifa_flags = IFF_UP | IFF_RUNNING;
  e->ifa.ifa_addr = (struct sockaddr*)&e->addr;
  e->ifa.ifa_netmask = (struct sockaddr*)&e->mask;
  *out = &e->ifa;
  return 0;
}

void freeifaddrs(struct ifaddrs* p)
{
  free(p);
}
