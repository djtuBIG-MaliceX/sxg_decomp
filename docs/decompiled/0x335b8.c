// sub_335B8 @ 0x335b8 size 0x7d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_335B8(char a1, int a2)
{
  int v2; // esi
  int i; // eax
  bool v4; // zf

  if ( a1 == 0 )
  {
    if ( *(_BYTE *)(a2 + 201) != 0 )
    {
      for ( i = *(_DWORD *)(a2 + 224); i != 0; i = *(_DWORD *)(i + 40) )
      {
        if ( *(_BYTE *)(i + 8) != 0 )
        {
          v4 = *(_BYTE *)(i + 135) == 1;
          *(_BYTE *)(i + 134) = 1;
          if ( v4 )
            *(_BYTE *)(i + 135) = 3;
        }
      }
    }
    else
    {
      v2 = *(_DWORD *)(a2 + 224);
      *(_BYTE *)(a2 + 213) = 0;
      while ( v2 != 0 )
      {
        if ( *(_BYTE *)(v2 + 8) != 0 )
        {
          if ( *(_BYTE *)(v2 + 135) != 0 )
            *(_BYTE *)(v2 + 135) = 3;
          else
            sub_37BF2(v2);
        }
        v2 = *(_DWORD *)(v2 + 40);
      }
      *(_BYTE *)(a2 + 204) = 0;
    }
  }
}

