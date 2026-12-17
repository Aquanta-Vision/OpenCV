// Stands in for Android's liblog, which the NDK ships only as a shared library, so the audit
// program can link statically and run under qemu without a device. OpenCV only calls this one.
#include <stdarg.h>
#include <stdio.h>

int __android_log_print(int priority, const char* tag, const char* format, ...) {
  (void)priority;
  va_list args;
  va_start(args, format);
  fprintf(stderr, "%s: ", tag);
  const int written = vfprintf(stderr, format, args);
  fputc('\n', stderr);
  va_end(args);
  return written;
}
