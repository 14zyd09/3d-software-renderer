#ifndef SV_FILE 
#define SV_FILE

#define SV_Fmt "%.*s"
#define SV_Param(sv) (sv).len, (sv).data
#include <string.h>
#include <sys/mman.h>
#include <fcntl.h>           
#include <sys/stat.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>

typedef struct {
	char *data;
	int len;
}SV;

SV file_to_sv(const char *file_name) {
	int fd = open(file_name, O_RDONLY, S_IRUSR);
	if (fd == -1) {
		printf("ERROR: cannot open file. %s", strerror(errno));
		exit(1);
	}

	struct stat statbuf;	
	if (fstat(fd, &statbuf)){
		printf("ERROR: cannot open file. %s", strerror(errno)); 
		exit(1);
	}

	size_t len = statbuf.st_size;
	char *file_string = mmap(NULL, len, PROT_READ, MAP_PRIVATE, fd, 0);
	if (file_string == MAP_FAILED){
		printf("ERROR: cannot open file. %s", strerror(errno)); 
		exit(1);
	}

	return (SV){
		.data = file_string,
		.len = len-1,// we don't care about null terminators
	};
}

void free_file_sv(SV sv){
	munmap(sv.data, sv.len);
}

SV cstr_to_sv(char *cstr) {
	return (SV){
		.data = cstr,
		.len = strlen(cstr)-1,
	};
}

SV chop_left(SV *sv, size_t ammt) {
	SV chopped = (SV){sv->data, ammt};
	sv->data += ammt;
	sv->len -= ammt;
	return chopped;
}
SV chop_right(SV *sv, size_t ammt) {
	SV chopped = (SV){sv->data + sv->len - ammt, ammt};
	sv->len -= ammt;
	return chopped;
}
SV chop_by_delim(SV *sv, const char delim)
{
	int len;
	for (len = 0; len <= sv->len; len++)
		if (sv->data[len] == delim) break;
	len++;
	SV answer = (SV){sv->data,len};
	sv->data += len;
	sv->len -= len;
	return answer;
}
#endif // SV_FILE
