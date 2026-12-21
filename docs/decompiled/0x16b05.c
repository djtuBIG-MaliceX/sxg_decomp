// sub_16B05 @ 0x16b05 size 0x110
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__userpurge sub_16B05@<eax>(int a1@<ebx>, int a2)
{
  int v2; // edi
  _DWORD *v3; // esi
  int v4; // esi
  int v5; // edi
  int (__stdcall *v6)(int); // eax
  int v7; // edx
  int v8; // edi
  int v9; // eax
  int v10; // ecx
  unsigned int v11; // edx
  unsigned int v12; // edi
  int v13; // ecx
  unsigned int v14; // eax
  int v15; // eax
  _DWORD *result; // eax

  v2 = 1 << (a2 & 0x1F);
  v3 = (int *)((char *)&dword_6E070[a2 >> 5] + a1);
  if ( (v2 & *v3) != 0 )
    sub_16A20(a1, a2);
  *v3 |= v2;
  v4 = *(int *)((char *)&dword_6B030[a2] + a1);
  v5 = *(_DWORD *)(v4 + 24) & 0x200;
  v6 = sub_162BC(v5);
  v7 = *(_DWORD *)(v4 + 320);
  *(_DWORD *)(v4 + 360) = v6;
  v8 = (v5 != 0) + 1;
  v9 = *(_DWORD *)(v4 + 328);
  v10 = v9 - v8 * v7;
  v11 = v9 + v8 * *(_DWORD *)(v4 + 324);
  v12 = v10 + v8;
  *(_DWORD *)(v4 + 48) = v9;
  *(_DWORD *)(v4 + 32) = v10;
  *(_DWORD *)(v4 + 44) = v11;
  *(_DWORD *)(v4 + 36) = v12;
  if ( v12 >= v11 )
  {
    if ( v9 == v11 )
      *(_DWORD *)(v4 + 36) = v10;
    else
      *(_DWORD *)(v4 + 36) = v9;
  }
  *(_DWORD *)(v4 + 76) = *(_DWORD *)(v4 + 244);
  *(_DWORD *)(v4 + 80) = *(_DWORD *)(v4 + 248);
  *(_DWORD *)(v4 + 84) = *(_DWORD *)(v4 + 252);
  v13 = *(_DWORD *)(v4 + 72);
  *(_DWORD *)(v4 + 256) = *(int *)((char *)&dword_6E0DC + a1) << 15;
  v14 = *(_DWORD *)(v4 + 336) | (*(_DWORD *)(v4 + 24) | *(int *)((char *)&dword_6E0F0 + a1)) & 0xFFFFFFEF;
  *(_DWORD *)(v4 + 68) = v13;
  *(_DWORD *)(v4 + 24) = v14;
  v15 = *(_DWORD *)(v4 + 332);
  *(_BYTE *)(v4 + 26) |= 0xCu;
  *(_DWORD *)(v4 + 64) = v15;
  *(_DWORD *)(v4 + 272) = 0;
  *(_DWORD *)(v4 + 128) = 0;
  *(_DWORD *)(v4 + 132) = 0;
  result = sub_16858(a1, a2);
  ++*(int *)((char *)&dword_6E0B0 + a1);
  return result;
}

