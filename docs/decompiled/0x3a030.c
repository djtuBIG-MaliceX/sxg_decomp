// sub_3A030 @ 0x3a030 size 0x71
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __fastcall sub_3A030(int a1, int a2, char a3)
{
  unsigned __int16 v3; // bx
  unsigned __int16 v4; // cx
  unsigned __int16 v6; // bx

  v3 = *(unsigned __int8 *)(a2 + 213);
  if ( *(_BYTE *)(a2 + 213) == 0 )
    return 0;
  v4 = 0;
  while ( a3 != *(_BYTE *)(v4 + a2 + 205) )
  {
    if ( ++v4 >= v3 )
      return 0;
  }
  v6 = v3 - 1;
  if ( v4 < v6 )
    qmemcpy((void *)(a2 + v4 + 205), (const void *)(a2 + v4 + 206), (unsigned __int16)(v6 - v4));
  *(_BYTE *)(a2 + 213) = v6;
  return 1;
}

