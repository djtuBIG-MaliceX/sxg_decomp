// sub_3154A @ 0x3154a size 0x45
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3154A(int a1, unsigned __int8 a2, char a3)
{
  int v3; // eax
  int v4; // eax

  if ( *(_BYTE *)(a1 + 2) == 0xFF )
  {
    v4 = *(_DWORD *)(a1 + 120);
    if ( v4 != 0 )
      return (unsigned __int8)sub_30EDB(2, *(_DWORD *)(a1 + 116) + ((a2 * (v4 >> 16) / 127) << 16)) >> 1;
    else
      LOBYTE(v3) = *(_BYTE *)(a1 + 73);
  }
  else
  {
    LOBYTE(v3) = a3;
  }
  return v3;
}

