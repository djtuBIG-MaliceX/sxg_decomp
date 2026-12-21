// sub_35BCE @ 0x35bce size 0x3c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_35BCE(int a1, __int16 a2)
{
  __int16 v2; // ax

  if ( byte_CF1E0 == 1 )
  {
    v2 = a2 + *(unsigned __int8 *)(*(_DWORD *)(a1 + 48) + 12) - 64;
    if ( v2 <= 127 )
    {
      if ( v2 < 0 )
        v2 = 0;
    }
    else
    {
      v2 = 127;
    }
  }
  else
  {
    v2 = a2;
  }
  return v2 >> 1;
}

