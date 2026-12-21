// sub_3A818 @ 0x3a818 size 0x6b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3A818(int a1, char a2)
{
  int i; // eax

  for ( i = *(_DWORD *)(a1 + 224); i != 0; i = *(_DWORD *)(i + 40) )
  {
    if ( *(_BYTE *)(i + 8) != 0
      && *(_BYTE *)(i + 126) == a2
      && (*(_BYTE *)(i + 132) & 0x7F) != 0
      && *(_BYTE *)(i + 141) != 0 )
    {
      if ( *(_BYTE *)(a1 + 201) != 0 )
      {
        if ( *(_BYTE *)(i + 134) == 0 || *(_BYTE *)(i + 135) == 1 )
        {
          LOWORD(i) = (unsigned __int16)sub_36AE6((char *)i);
          return i;
        }
      }
      else if ( *(_BYTE *)(i + 135) != 3 )
      {
        LOWORD(i) = sub_36A99((char *)i);
        return i;
      }
    }
  }
  return i;
}

