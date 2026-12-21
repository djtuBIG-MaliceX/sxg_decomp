// sub_35474 @ 0x35474 size 0x8f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_35474@<eax>(int a1@<ebx>, int a2@<esi>, int a3)
{
  __int16 v3; // di
  unsigned __int16 v4; // ax
  __int16 v6; // [esp+0h] [ebp-4h]
  __int16 v7; // [esp+0h] [ebp-4h]

  v6 = *(unsigned __int8 *)(a1 + 33);
  if ( *(_BYTE *)(a2 + 3) == 2 )
    v6 = sub_35B96(a2, a3, *(unsigned __int8 *)(a1 + 33));
  v7 = word_50B98[v6];
  sub_3C164(a1, a3);
  v3 = *(_WORD *)(a3 + 4) + v7;
  if ( v3 < 0 )
    v3 = 0;
  if ( v3 > 4095 )
    v3 = 4095;
  *(_WORD *)(a2 + 26) = v3;
  sub_361D5(a2, a1, a3);
  v4 = v3 + *(_WORD *)(a2 + 28);
  *(_BYTE *)(a2 + 81) = -16;
  sub_35D9D(a2, v4);
  *(_BYTE *)(a2 + 81) = -63;
  return sub_35E3E(a2, a1);
}

