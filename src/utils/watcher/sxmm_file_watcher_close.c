//################################
//### Author: Reymon Dev       ###
//### Date:   13. August. 2026 ###
//### Update: 13. August. 2026 ###
//### License: AGPL-3-or-later ###
//################################

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <sys/inotify.h>
#include <poll.h>
#include <TwsClient.h>

//###############
//### Watcher ###
//###############

void sxmm_file_watcher_close(SXMMFileWatcher_t* watcher) {
	inotify_rm_watch(watcher -> fd, watcher -> wd);
	close(watcher -> fd);
}