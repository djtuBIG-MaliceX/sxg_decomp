// sub_344C2 @ 0x344c2 size 0xdc
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __userpurge sub_344C2@<ax>(int a1@<eax>, int a2)
{
  LOWORD(a1) = *(_WORD *)(a2 + 186);
  if ( (_WORD)a1 != 0 )
  {
    if ( (_WORD)a1 == 0xE000 )
      a1 = -100;
    else
      a1 = (__int16)a1 / 82;
  }
  if ( *(_BYTE *)(a2 + 29) != 64 && *(_BYTE *)(a2 + 107) != 0 )
    a1 += (51527 * *(unsigned __int8 *)(a2 + 107) * (*(char *)(a2 + 29) - 64)) >> 16;
  if ( *(_BYTE *)(a2 + 70) != 64 && *(_BYTE *)(a2 + 109) != 0 )
    a1 += (51527 * *(unsigned __int8 *)(a2 + 109) * (*(char *)(a2 + 70) - 64)) >> 16;
  if ( *(_BYTE *)(a2 + 83) != 64 && *(_BYTE *)(a2 + 194) != 0 )
    a1 += (51527 * *(unsigned __int8 *)(a2 + 194) * (*(char *)(a2 + 83) - 64)) >> 16;
  if ( *(_BYTE *)(a2 + 90) != 64 && *(_BYTE *)(a2 + 195) != 0 )
    a1 += (51527 * *(unsigned __int8 *)(a2 + 195) * (*(char *)(a2 + 90) - 64)) >> 16;
  return a1;
}

