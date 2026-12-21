// sub_36CE1 @ 0x36ce1 size 0x60
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_36CE1(int a1, char a2)
{
  int i; // eax
  char v3; // cl

  for ( i = *(_DWORD *)(a1 + 224); i != 0; i = *(_DWORD *)(i + 40) )
  {
    if ( *(_BYTE *)(i + 8) != 0 && *(_BYTE *)(i + 126) == a2 )
    {
      if ( *(_BYTE *)(a1 + 201) != 0 )
      {
        v3 = *(_BYTE *)(i + 135);
        if ( v3 != 3 && *(_BYTE *)(i + 134) == 0 || v3 == 1 )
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

