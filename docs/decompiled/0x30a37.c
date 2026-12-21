// sub_30A37 @ 0x30a37 size 0x3e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_30A37(int a1)
{
  int i; // ecx
  int j; // eax

  for ( i = dword_E8A0C; i != 0; i = *(_DWORD *)(i + 100) )
  {
    for ( j = **(_DWORD **)(i + 92); j != 0; j = *(_DWORD *)(j + 20) )
    {
      if ( *(_DWORD *)(j + 16) == a1 )
      {
        *(_BYTE *)(j + 4) = 0;
        *(_BYTE *)(j + 5) = 0;
        *(_BYTE *)(j + 6) = 0;
        *(_BYTE *)(j + 7) = 0;
        *(_BYTE *)(j + 8) = 0;
      }
    }
  }
}

