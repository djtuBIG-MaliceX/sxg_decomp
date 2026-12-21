// sub_3C366 @ 0x3c366 size 0x19
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __usercall sub_3C366@<al>(__int16 a1@<ax>, int a2@<ecx>)
{
  __int16 v2; // dx
  unsigned __int16 v3; // ax

  v2 = *(unsigned __int8 *)(a2 + 116);
  *(_BYTE *)(a2 + 119) += a1;
  v3 = v2 + a1;
  if ( v3 > 0x7Fu )
    LOBYTE(v3) = 127;
  *(_BYTE *)(a2 + 116) = v3;
  return 2 * v3;
}

