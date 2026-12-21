// sub_17BEE @ 0x17bee size 0x169
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_17BEE@<eax>(int a1@<eax>, int *a2, int a3, int a4)
{
  int v5; // ebx
  _DWORD *v6; // eax
  int v7; // ecx
  int i; // edx
  int v9; // eax
  int v10; // eax
  int v11; // eax
  int v12; // edx
  int v13; // ecx
  int v14; // ebx
  int v15; // edi
  _DWORD *v16; // eax
  _DWORD *v17; // esi
  int j; // ecx
  int v20; // [esp+10h] [ebp-Ch]
  int v21; // [esp+14h] [ebp-8h]
  int v22; // [esp+18h] [ebp-4h]
  int v23; // [esp+28h] [ebp+Ch]
  int v24; // [esp+2Ch] [ebp+10h]

  v5 = sub_17BD9(a3, *(int *)((char *)&dword_6E0D8 + a1));
  sub_173B3(9, a4, 1);
  sub_173B3(9, v5, 0);
  v6 = (int *)((char *)dword_6E070 + a1);
  v7 = 0;
  for ( i = 16; i != 0; --i )
    v7 += *v6++;
  if ( v7 != 0 )
    sub_1731C((int *)((char *)&dword_6E0B8 + a1), *(int *)((char *)&dword_6E0C8 + a1));
  while ( *(int *)((char *)&dword_6E0B0 + a1) > *(int *)((char *)&dword_6E0B8 + a1) )
  {
    v9 = sub_16C15(a1);
    sub_16D60(a1, v9);
  }
  if ( dword_57480 != 0 )
  {
    dword_57480 = 0;
    v22 = a1 + 32800;
    v10 = a1 + 32;
  }
  else
  {
    v22 = a1 + 32;
    v10 = a1 + 32800;
    dword_57480 = 1;
  }
  v24 = v10;
  v21 = *(_DWORD *)(a1 + 65568);
  v11 = sub_17BD9(a3, *(int *)((char *)&dword_6E0D4 + a1));
  v13 = *(_DWORD *)((char *)&word_10024 + a1);
  v14 = v11 - v13;
  v20 = v13;
  if ( v11 - v13 <= 0 )
  {
    v23 = 1;
    v15 = v13 - v11;
    if ( v13 != v11 )
      sub_16679(v22 + v12 * v11, v24, v13 - v11);
  }
  else
  {
    sub_16644(v24, (v14 + 127) & 0xFFFFFF80);
    v23 = sub_17A14(a1, v24, (v14 + 127) & 0xFFFFFF80);
    v15 = ((v14 + 127) & 0xFFFFFF80) - v14;
    sub_16679(v24, v22 + v21 * v20, v14);
    if ( v15 != 0 )
      sub_16679(v24 + v21 * v14, v24, v15);
  }
  *a2 = v22;
  v16 = (int *)((char *)dword_6E070 + a1);
  *(_DWORD *)((char *)&word_10024 + a1) = v15;
  v17 = (_DWORD *)((char *)&unk_6D110 + a1);
  for ( j = 16; j != 0; --j )
  {
    *v17 = *v16++;
    v17 += 64;
  }
  return v23;
}

