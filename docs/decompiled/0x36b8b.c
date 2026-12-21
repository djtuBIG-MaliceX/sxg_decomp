// sub_36B8B @ 0x36b8b size 0x55
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_36B8B(char *a1)
{
  __int16 result; // ax
  __int16 v2; // ax
  char *v3; // ecx
  int i; // esi

  result = (unsigned __int8)a1[128];
  if ( a1[128] != 0 )
  {
    v2 = result - 1;
    if ( v2 > 0 )
    {
      v3 = a1;
      for ( i = (unsigned __int16)v2; i != 0; --i )
      {
        v3 = (char *)&unk_D3A80 + 148 * *((__int16 *)v3 + 65);
        v3[128] = v2;
      }
      *((_WORD *)v3 + 65) = *((_WORD *)a1 + 65);
    }
    a1[5] = 0;
    return sub_3C8AC(a1);
  }
  return result;
}

