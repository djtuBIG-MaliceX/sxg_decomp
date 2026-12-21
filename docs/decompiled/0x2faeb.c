// sub_2FAEB @ 0x2faeb size 0x3e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_2FAEB(int a1, int a2, unsigned __int16 a3, unsigned __int8 *a4)
{
  int v4; // esi
  int v5; // eax

  v4 = *(_DWORD *)(dword_E8C80 + 4);
  v5 = *(_DWORD *)dword_E8C80;
  if ( *(_DWORD *)dword_E8C80 != 0 )
  {
    while ( 1 )
    {
      --v5;
      if ( (unsigned __int16)*(_DWORD *)v4 == a3 )
        break;
      v4 += 4;
      if ( v5 == 0 )
        return v5;
    }
    LOWORD(v5) = *a4;
    *(_WORD *)(v4 + 2) = v5;
  }
  return v5;
}

