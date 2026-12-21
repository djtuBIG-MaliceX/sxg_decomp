// sub_18149 @ 0x18149 size 0x3f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned int __userpurge sub_18149@<eax>(int a1@<eax>, int a2, int a3)
{
  _DWORD *v3; // eax

  if ( a3 == 0 )
    return *(unsigned int *)((char *)&dword_6E0F0 + a1) >> 31;
  *(_BYTE *)(a1 + 450803) &= ~0x80u;
  v3 = (int *)((char *)&dword_6E0F0 + a1);
  if ( a2 == 1 )
    *v3 |= 0x80000000;
  sub_208AF(29, a2);
  return 0;
}

