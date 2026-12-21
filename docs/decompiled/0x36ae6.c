// sub_36AE6 @ 0x36ae6 size 0x41
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char *__stdcall sub_36AE6(char *a1)
{
  char *result; // eax
  int v2; // edx
  bool v3; // zf

  result = a1;
  if ( a1[128] != 0 )
  {
    v2 = (unsigned __int8)a1[128];
    do
    {
      v3 = result[135] == 1;
      result[134] = 1;
      if ( v3 )
        result[135] = 3;
      result = (char *)&unk_D3A80 + 148 * *((__int16 *)result + 65);
      --v2;
    }
    while ( v2 != 0 );
  }
  return result;
}

