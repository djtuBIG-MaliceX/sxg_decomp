// sub_3ACAF @ 0x3acaf size 0x3f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3ACAF(int a1, char a2)
{
  int i; // eax

  if ( *(_BYTE *)(a1 + 202) != 0 )
  {
    for ( i = *(_DWORD *)(a1 + 224); i != 0; i = *(_DWORD *)(i + 40) )
    {
      if ( *(_BYTE *)(i + 8) != 0 && *(_BYTE *)(i + 126) == a2 && *(_BYTE *)(i + 135) != 0 )
        return 1;
    }
  }
  return 0;
}

