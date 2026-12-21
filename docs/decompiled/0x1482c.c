// __sptype @ 0x1482c size 0x5b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __cdecl _sptype(int a1, int a2)
{
  if ( a2 == 2146435072 )
  {
    if ( a1 == 0 )
      return 1;
  }
  else if ( a2 == -1048576 && a1 == 0 )
  {
    return 2;
  }
  if ( (HIWORD(a2) & 0x7FF8) == 0x7FF8 )
    return 3;
  if ( (HIWORD(a2) & 0x7FF8) == 0x7FF0 && (((unsigned int)&unk_7FFFF & a2) != 0 || a1 != 0) )
    return 4;
  return 0;
}

