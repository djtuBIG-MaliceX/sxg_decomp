// sub_3C9AE @ 0x3c9ae size 0x76
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3C9AE(__int16 **a1, unsigned __int16 a2)
{
  int *v2; // ecx
  int i; // esi
  int v4; // edi
  int v5; // edi
  int v6; // eax
  __int16 result; // ax

  if ( (__int16)a2 > 0 )
  {
    v2 = (int *)a1;
    for ( i = a2; i != 0; --i )
    {
      v4 = *v2++;
      *(_BYTE *)(v4 + 128) = a2;
    }
  }
  if ( (__int16)a2 <= 1 )
  {
    result = **a1;
    (*a1)[65] = result;
  }
  else
  {
    v5 = 0;
    if ( (__int16)a2 - 1 > 0 )
    {
      v6 = 0;
      do
      {
        ++v5;
        a1[v6][65] = *a1[v6 + 1];
        v6 = (__int16)v5;
      }
      while ( (__int16)v5 < (__int16)a2 - 1 );
    }
    result = **a1;
    a1[(__int16)a2 - 1][65] = result;
  }
  return result;
}

