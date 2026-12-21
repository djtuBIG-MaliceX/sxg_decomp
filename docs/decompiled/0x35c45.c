// sub_35C45 @ 0x35c45 size 0xf2
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __userpurge sub_35C45@<ax>(int a1@<eax>, int a2)
{
  int v2; // eax
  int v3; // eax
  __int16 v4; // dx
  __int16 v5; // dx
  __int16 v6; // dx
  __int16 v7; // dx

  LOWORD(a1) = *(unsigned __int8 *)(a2 + 24);
  v2 = a1 - 64;
  if ( byte_CF1E0 == 1 )
  {
    v3 = 16 * v2;
  }
  else if ( (v2 & 0x8000u) != 0 )
  {
    v3 = (unsigned __int16)-word_4EF90[-(__int16)v2];
  }
  else
  {
    v3 = word_4EF90[(__int16)v2];
  }
  if ( *(_WORD *)(a2 + 110) != 0x2000 )
    v3 += ((*(__int16 *)(a2 + 110) - 0x2000) * (__int16)((*(char *)(a2 + 36) - 64) << 8)) >> 16;
  v4 = *(char *)(a2 + 30);
  if ( v4 != 64 && *(_BYTE *)(a2 + 107) != 0 )
    LOWORD(v3) = ((__int16)(*(unsigned __int8 *)(a2 + 107) * (v4 - 64)) >> 2) + v3;
  v5 = *(char *)(a2 + 71);
  if ( v5 != 64 && *(_BYTE *)(a2 + 109) != 0 )
    LOWORD(v3) = ((__int16)(*(unsigned __int8 *)(a2 + 109) * (v5 - 64)) >> 2) + v3;
  v6 = *(char *)(a2 + 84);
  if ( v6 != 64 && *(_BYTE *)(a2 + 194) != 0 )
    LOWORD(v3) = ((__int16)(*(unsigned __int8 *)(a2 + 194) * (v6 - 64)) >> 2) + v3;
  v7 = *(char *)(a2 + 91);
  if ( v7 != 64 && *(_BYTE *)(a2 + 195) != 0 )
    LOWORD(v3) = ((__int16)(*(unsigned __int8 *)(a2 + 195) * (v7 - 64)) >> 2) + v3;
  return v3;
}

