#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#define BUF_MAX 128

/* Safe string length — no reliance on strlen from unknown buffers */
static size_t safe_len(const char *s, size_t max) {
  size_t n = 0;
  while (n < max && s[n] != '\0')
    n++;
  return n;
}

/* Safe copy — always NUL-terminates */
static size_t safe_copy(char *dst, const char *src, size_t dst_sz) {
  if (!dst || dst_sz == 0)
    return 0;
  size_t i = 0;
  while (i < dst_sz - 1 && src[i] != '\0') {
    dst[i] = src[i];
    i++;
  }
  dst[i] = '\0';
  return i;
}

/* Reverse in-place */
static void reverse(char *s, size_t len) {
  size_t lo = 0, hi = len - 1;
  while (lo < hi) {
    char tmp = s[lo];
    s[lo] = s[hi];
    s[hi] = tmp;
    lo++;
    hi--;
  }
}

/* Check palindrome */
static bool is_palindrome(const char *s, size_t len) {
  for (size_t lo = 0, hi = len - 1; lo < hi; lo++, hi--)
    if (s[lo] != s[hi])
      return false;
  return true;
}

/* Naive pattern search — returns index or -1 */
static int find_substr(const char *haystack, const char *needle, size_t hlen,
                       size_t nlen) {
  if (nlen == 0)
    return 0;
  if (nlen > hlen)
    return -1;
  for (size_t i = 0; i <= hlen - nlen; i++) {
    size_t j = 0;
    while (j < nlen && haystack[i + j] == needle[j])
      j++;
    if (j == nlen)
      return (int)i;
  }
  return -1;
}

int main(void) {
  char buf[BUF_MAX];
  const char *src = "embedded systems";

  size_t len = safe_len(src, BUF_MAX);
  printf("len('%s') = %zu\n", src, len);

  safe_copy(buf, src, sizeof(buf));
  printf("copy: '%s'\n", buf);

  reverse(buf, len);
  printf("reversed: '%s'\n", buf);

  const char *pal = "racecar";
  printf("'%s' palindrome? %s\n", pal,
         is_palindrome(pal, safe_len(pal, BUF_MAX)) ? "yes" : "no");

  const char *hay = "hello embedded world";
  const char *ndl = "embedded";
  int idx =
      find_substr(hay, ndl, safe_len(hay, BUF_MAX), safe_len(ndl, BUF_MAX));
  printf("find '%s' in '%s' → idx %d\n", ndl, hay, idx);
  return 0;
}
