#ifndef DELCOMS
#define DELCOMS 1

#include <stdio.h>
#define TAG_KEEP 'k'
#define TAG_END  'e'
#define TAG_NONE 'n'
#define TAG_COMM 'c'
#define MXLEN 100000

typedef struct {
  char s;
  char tag;
} tagchar_t;

typedef struct {
  char       *s;
  long int size;
} tagged_arr;

tagged_arr delTaggedComsAndPrint(tagchar_t *str, int size, char *buf) {
  if (size <= 0) {
    size = MXLEN;
  }
  
  for (int i = 0; i < size; i++) {
    if (str[i].tag == TAG_KEEP) {
      buf[i] = str[i].s;
    } else if (str[i].tag == TAG_COMM) {
      buf[i] = ' ';
    }
  }
  buf[size] = '\0';
  static tagged_arr arr;
  arr.size = (unsigned long int) size;
  arr.s = buf;
  return arr;
}

static inline int newlinehandler(bool *incom, bool *inlncom, bool *closingastr, bool *instr, bool *escaped, bool *insinglestr, tagchar_t *str, int index) {
  if (*escaped) {
    str[index].tag = TAG_COMM;
    *escaped = false;
    return 0;
  } else if (*incom) {
    str[index].tag = TAG_COMM;
    if (*closingastr) {
      *closingastr = false;
    }
    return 0;
  } else if (*inlncom) {
    str[index].tag = TAG_COMM;
    *inlncom = false;
    return 0;
  } else if (*instr || *insinglestr) {
    return -1;
  } else {
    str[index].tag = TAG_KEEP;
    return 0;
  }
  return 0;
}

static inline void backslashhandler(bool *incom, bool *inlncom, bool *slash, bool *astr, bool *closingastr, bool *escaped, tagchar_t *str, int index) {
  if (*escaped) {
    *escaped = false;
    str[index].tag = TAG_COMM;
    return;
  } else if (*incom || *inlncom) {
    str[index].tag = TAG_COMM;
    if (*closingastr) {
      *closingastr = false;
    }
    return;
  } else if (*slash && !*astr) {
    *slash = false;
  }
  if (!*escaped) {
    str[index].tag = TAG_COMM;
    *escaped = true;
    return;
  }
  return;
}

static inline void charhandler(bool *incom, bool *inlncom, bool *slash, bool *astr, bool *closingastr, bool *instr, bool *escaped, bool *insinglestr, bool keep_str, tagchar_t *str, int index) {
  if (*escaped) {
    *escaped = false;
    str[index].tag = TAG_COMM;
    return;
  } else if (*incom || *inlncom) {
    str[index].tag = TAG_COMM;
    if (*closingastr) {
      *closingastr = false;
    }
    return;
  } else if (*slash && !*astr) {
    *slash = false;
    
   } else if (*instr) {
     str[index].tag = keep_str ? TAG_KEEP : TAG_COMM;
     return;
   }
  
  if (*insinglestr) {
    *insinglestr = false;
    str[index].tag = keep_str ? TAG_KEEP : TAG_COMM;
    return;
  } else {
    *insinglestr = true;
    str[index].tag = keep_str ? TAG_KEEP : TAG_COMM;
    return;
  }
  return;
}

static inline void quotehandler(bool *incom, bool *inlncom, bool *slash, bool *astr, bool *closingastr, bool *instr, bool *escaped, bool *insinglestr, bool keep_str, tagchar_t *str, int index) {
  if (*escaped) {
    *escaped = false;
    str[index].tag = TAG_COMM;
    return;
  } else if (*incom || *inlncom) {
    str[index].tag = TAG_COMM;
    if (*closingastr) {
      *closingastr = false;
    }
    return;
  } else if (*slash && !*astr) {
    *slash = false;
  } else if (*insinglestr) {
    str[index].tag = keep_str ? TAG_KEEP : TAG_COMM;
    return;
  }
  if (*instr) {
    *instr = false;
    str[index].tag = keep_str ? TAG_KEEP : TAG_COMM;
    return;
  } else {
    *instr = true;
    str[index].tag = keep_str ? TAG_KEEP : TAG_COMM;
    return;
  }
  return;
}

static inline void asterikhandler(bool *incom, bool *inlncom, bool *slash, bool *astr, bool *closingastr, bool *instr, bool *escaped, bool *insinglestr, bool keep_str, tagchar_t *str, int index) {
  if (*escaped) {
    *escaped = false;
    str[index].tag = TAG_COMM;
    return;
  } else if (*instr || *insinglestr) {
    str[index].tag = keep_str ? TAG_KEEP : TAG_COMM;
    return;
  } else if (*inlncom) {
    str[index].tag = TAG_COMM;
    return;
  } else if (*closingastr) {
    str[index].tag = TAG_COMM;
    return;
  } else if (*slash && !*astr) {
    *astr = true;
    *incom = true;
    str[index    ].tag = TAG_COMM;
    str[index - 1].tag = TAG_COMM;
  } else if (*incom) {
    *closingastr = true;
    str[index].tag = TAG_COMM;
    return;
  }
}

static inline void slashhandler(bool *incom, bool *inlncom, bool *slash, bool *astr, bool *closingastr, bool *instr, bool *escaped, bool *insinglestr, bool keep_str, tagchar_t *str, int index) {
  if (*escaped) {
    *escaped = false;
    str[index].tag = TAG_COMM;
    return;
  } else if (*instr || *insinglestr) {
    str[index].tag = keep_str ? TAG_KEEP : TAG_COMM;
    return;
  } else if (*inlncom) {
    str[index].tag = TAG_COMM;
    return;
  } else if (*slash && !*astr) {
    *inlncom = true;
    str[index    ].tag = TAG_COMM;
    str[index - 1].tag = TAG_COMM;
    return;
  } else if (*closingastr) {
    *closingastr = *astr = *slash = *incom = false;
    
    str[index].tag = TAG_COMM;
    return;
  } else if (!*slash) {
    *slash = true;
    str[index].tag = TAG_KEEP;
    return;
  }
}

static inline void defaulthandler(bool *incom, bool *inlncom, bool *slash, bool *closingastr, bool *instr, bool *escaped, bool *insinglestr, bool keep_str, tagchar_t *str, int index) {
  if (*escaped) {
    *escaped = false;
    str[index].tag = TAG_COMM;
    return;
  } else if (*instr || *insinglestr) {
    str[index].tag = keep_str ? TAG_KEEP : TAG_COMM;
    return;
  } else if (*incom || *inlncom) {
    str[index].tag = TAG_COMM;
    if (*closingastr) {
      *closingastr = false;
    }
    return;
  } else if (*slash) {
    *slash = false;
    str[index].tag = TAG_KEEP;
    return;
  } else {
    str[index].tag = TAG_KEEP;
    return;
  }
}

int resolvecoms(bool *incom, bool *inlncom, bool *slash, bool *astr, bool *closingastr, bool *instr, bool *escaped, bool *insinglestr, bool keep_str, tagchar_t *str, int index) {
  int retval = 0;
  switch(str[index].s) {
    case '\\':
      backslashhandler(incom, inlncom, slash, astr, closingastr, escaped, str, index);
      break;
    case '\'':
      charhandler(incom, inlncom, slash, astr, closingastr, instr, escaped, insinglestr, keep_str, str, index);
      break;
    case '\"':
      quotehandler(incom, inlncom, slash, astr, closingastr, instr, escaped, insinglestr, keep_str, str, index);
      break;
    case '/':
      slashhandler(incom, inlncom, slash, astr, closingastr, instr, escaped, insinglestr, keep_str, str, index);
      break;
    case '*':
      asterikhandler(incom, inlncom, slash, astr, closingastr, instr, escaped, insinglestr, keep_str, str, index);
      break;
    case '\n':
      if (newlinehandler(incom, inlncom, closingastr, instr, escaped, insinglestr, str, index) == -1) {
        retval = -1;
      }
      break;
    default:
      defaulthandler(incom, inlncom, slash, closingastr, instr, escaped, insinglestr, keep_str, str, index);
      break;
  }
  return retval;
}

tagged_arr init(char txt[], bool keep_str) {
  tagchar_t str[MXLEN];
  char s;
  static char buf[MXLEN];
  int i = 0;
  while((s = txt[i]) != '\0') {
    str[i].s = s;
    str[i].tag = TAG_NONE;
    i++;
  }
  str[i].s = '\0';
  str[i].tag = TAG_END;
  int ln_i = 0, line = 1;
  static char curr_line[1000];
  char *prev_line = curr_line;
  curr_line[0] = '\0';
  bool incom = false, escaped = false, isinsinglestr = false, inlncom = false, slash = false, astr = false, closingastr = false, instr = false;
  for(int j = 0; j < i; j++) {
    curr_line[ln_i] = str[j].s;
    if (str[j].s != '\n') {
      ln_i++;
    } else {
      line++;
      curr_line[ln_i] = '\0';
      prev_line = curr_line;
      ln_i = 0;
    }
    if (resolvecoms(&incom, &inlncom, &slash, &astr, &closingastr, &instr, &escaped, &isinsinglestr, keep_str, str, j) == -1) {
      static tagged_arr retarr;
      retarr.s = prev_line;
      retarr.size = -1 * line;
      return retarr;
    }
  }
  return delTaggedComsAndPrint(str, i, buf);
}

#endif // DELCOMS
