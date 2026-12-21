// sub_169C2 @ 0x169c2 size 0x5e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_169C2(int a1)
{
  int v2; // ebp
  unsigned int *v3; // edi
  unsigned int *v4; // edi
  int result; // eax
  int i; // [esp+14h] [ebp+4h]

  v2 = 512;
  memset((char *)dword_6E070 + a1, 0, 0x40u);
  v3 = (unsigned int *)((char *)dword_6B030 + a1);
  for ( i = 512; i != 0; --i )
    sub_16962(*v3++, a1);
  v4 = (unsigned int *)((char *)&dword_6B830 + a1);
  do
  {
    result = sub_16962(*v4++, a1);
    --v2;
  }
  while ( v2 != 0 );
  *(int *)((char *)&dword_6E0B0 + a1) = 0;
  *(int *)((char *)&dword_6E0B4 + a1) = 0;
  return result;
}

