// sub_17FDD @ 0x17fdd size 0x33
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_17FDD(int a1, int a2, int a3)
{
  int result; // eax
  int *v4; // ecx

  result = 0;
  v4 = (int *)&unk_57244;
  while ( a1 != *(v4 - 1) || a2 != *v4 || a3 != v4[1] )
  {
    v4 += 5;
    ++result;
    if ( (int)v4 >= (int)&dword_572F8 )
      return -1;
  }
  return result;
}

