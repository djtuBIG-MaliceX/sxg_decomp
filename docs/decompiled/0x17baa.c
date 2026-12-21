// sub_17BAA @ 0x17baa size 0x2f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__stdcall sub_17BAA(_DWORD *a1, int a2, int a3)
{
  _DWORD *result; // eax
  int v4; // ecx
  int v5; // ecx
  int v6; // ecx

  result = a1;
  v4 = *a1;
  if ( *a1 != a2 )
  {
    if ( *a1 <= a2 )
    {
      v6 = a3 + v4;
      *a1 = v6;
      if ( v6 <= a2 )
        return result;
    }
    else
    {
      v5 = v4 - a3;
      *a1 = v5;
      if ( v5 >= a2 )
        return result;
    }
    *a1 = a2;
  }
  return result;
}

