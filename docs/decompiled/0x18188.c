// sub_18188 @ 0x18188 size 0xe2
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_18188(unsigned int *a1)
{
  unsigned int v2; // eax
  int v3; // esi
  int v4; // edi
  int *v5; // eax
  int v6; // ecx
  int i; // ebx
  _DWORD *v8; // eax
  char *v9; // ecx

  if ( *a1 != 0 )
    return 4;
  if ( sub_1618F(0, 1) == 0 )
    return 1;
  v2 = sub_17F92(1);
  v3 = v2;
  if ( v2 == 0 )
  {
LABEL_8:
    dword_57488 = 0;
    return 1;
  }
  *a1 = v2;
  if ( sub_2069C() != 0 )
  {
    sub_2038F();
    goto LABEL_8;
  }
  v4 = 512;
  v5 = (int *)((char *)dword_6B030 + v3);
  v6 = v3 + 65584;
  for ( i = 512; i != 0; --i )
  {
    *v5++ = v6;
    v6 += 364;
  }
  v8 = (int *)((char *)dword_6B830 + v3);
  v9 = (char *)sub_3D830 + v3;
  do
  {
    *v8++ = v9;
    v9 += 364;
    --v4;
  }
  while ( v4 != 0 );
  *(int *)((char *)&dword_6E0B8 + v3) = 32;
  sub_178F9(100, 1);
  *(int *)((char *)&dword_6E0F0 + v3) = *(int *)((char *)&dword_6E0F0 + v3) & 0xB7FFFFFF | 0x40000000;
  sub_18149(v3, 0, 1);
  sub_27D12(0);
  sub_18010(0x5622u, v3, 22050, 0x5622u, 1);
  sub_17998();
  sub_2FB3F();
  return 0;
}

