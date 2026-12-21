// sub_3B487 @ 0x3b487 size 0xb0
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __usercall sub_3B487@<al>(int a1@<eax>)
{
  int v1; // edx
  bool v2; // zf
  char v3; // cl

  if ( *(_BYTE *)(a1 + 310) > *(_BYTE *)(*(_DWORD *)(a1 + 272) + 13) )
    goto LABEL_8;
  v1 = *(_DWORD *)(a1 + 276);
  *(_WORD *)(a1 + 292) = 0;
  *(_BYTE *)(a1 + 314) = 0;
  v2 = *(_BYTE *)(a1 + 309) == 0;
  *(_BYTE *)(a1 + 315) = *(_BYTE *)(v1 + 12) & 0x3F;
  if ( !v2 )
  {
    do
    {
      ++*(_WORD *)(a1 + 292);
      v3 = *(_BYTE *)(a1 + 315);
      *(_DWORD *)(a1 + 276) += 16;
      *(_BYTE *)(a1 + 314) += v3 + 1;
      ++*(_DWORD *)(a1 + 280);
      *(_BYTE *)(a1 + 315) = *(_BYTE *)(*(_DWORD *)(a1 + 276) + 12) & 0x3F;
    }
    while ( *(_BYTE *)(a1 + 309) > *(_BYTE *)(a1 + 314) );
  }
  if ( *(_BYTE *)(a1 + 309) < *(_BYTE *)(a1 + 314) )
  {
LABEL_8:
    *(_BYTE *)(a1 + 325) = 1;
  }
  else
  {
    if ( (*(_BYTE *)(*(_DWORD *)(a1 + 276) + 9) & 4) == 0 )
      return 1;
    *(_BYTE *)(a1 + 325) = 2;
  }
  return 0;
}

