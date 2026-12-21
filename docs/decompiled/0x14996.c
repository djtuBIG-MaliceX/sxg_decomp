// sub_14996 @ 0x14996 size 0x241
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned int __cdecl sub_14996(int a1, unsigned int *a2, DWORD a3, int a4, double *a5, double *a6)
{
  int v6; // esi
  char v7; // al
  unsigned int *v8; // edi
  int v9; // eax
  int v10; // ecx
  int v11; // eax
  char v12; // al
  int v13; // eax
  unsigned int v14; // eax
  int v15; // eax
  unsigned int v16; // eax
  double *v17; // ebx
  int v18; // ecx
  int v19; // eax
  int v20; // eax
  int v21; // eax
  unsigned int v22; // eax
  int v23; // eax
  int v24; // eax
  unsigned int result; // eax

  v6 = a1;
  *(_DWORD *)(a1 + 4) = 0;
  *(_DWORD *)(v6 + 8) = 0;
  *(_DWORD *)(v6 + 12) = 0;
  v7 = a3;
  if ( (a3 & 0x10) != 0 )
  {
    *(_DWORD *)(v6 + 4) |= 1u;
    a3 = 0xC000008F;
  }
  if ( (v7 & 2) != 0 )
  {
    *(_DWORD *)(v6 + 4) |= 2u;
    a3 = 0xC0000093;
  }
  if ( (v7 & 1) != 0 )
  {
    *(_DWORD *)(v6 + 4) |= 4u;
    a3 = 0xC0000091;
  }
  if ( (v7 & 4) != 0 )
  {
    *(_DWORD *)(v6 + 4) |= 8u;
    a3 = 0xC000008E;
  }
  if ( (v7 & 8) != 0 )
  {
    *(_DWORD *)(v6 + 4) |= 0x10u;
    a3 = 0xC0000090;
  }
  v8 = a2;
  *(_DWORD *)(v6 + 8) ^= (*(_DWORD *)(v6 + 8) ^ ~(16 * *a2)) & 0x10;
  v9 = *(_DWORD *)(v6 + 8) ^ ((unsigned __int8)*(_DWORD *)(v6 + 8) ^ (unsigned __int8)~(2 * *v8)) & 8;
  *(_DWORD *)(v6 + 8) = v9;
  v10 = v9 ^ ((unsigned __int8)v9 ^ (unsigned __int8)~(unsigned __int8)(*v8 >> 1)) & 4;
  *(_DWORD *)(v6 + 8) = v10;
  v11 = v10 ^ ((unsigned __int8)v10 ^ (unsigned __int8)~(unsigned __int8)(*v8 >> 3)) & 2;
  *(_DWORD *)(v6 + 8) = v11;
  *(_DWORD *)(v6 + 8) = v11 ^ ((unsigned __int8)v11 ^ (unsigned __int8)~(unsigned __int8)(*v8 >> 5)) & 1;
  v12 = sub_14E1F();
  if ( (v12 & 1) != 0 )
    *(_DWORD *)(v6 + 12) |= 0x10u;
  if ( (v12 & 4) != 0 )
    *(_DWORD *)(v6 + 12) |= 8u;
  if ( (v12 & 8) != 0 )
    *(_DWORD *)(v6 + 12) |= 4u;
  if ( (v12 & 0x10) != 0 )
    *(_DWORD *)(v6 + 12) |= 2u;
  if ( (v12 & 0x20) != 0 )
    *(_DWORD *)(v6 + 12) |= 1u;
  v13 = *v8 & 0xC00;
  switch ( v13 )
  {
    case 0:
      *(_DWORD *)v6 &= 0xFFFFFFFC;
      break;
    case 1024:
      v14 = *(_DWORD *)v6 & 0xFFFFFFFC | 1;
      goto LABEL_28;
    case 2048:
      v14 = *(_DWORD *)v6 & 0xFFFFFFFC | 2;
LABEL_28:
      *(_DWORD *)v6 = v14;
      break;
    case 3072:
      *(_DWORD *)v6 |= 3u;
      break;
    default:
      break;
  }
  v15 = *v8 & 0x300;
  switch ( v15 )
  {
    case 0:
      v16 = *(_DWORD *)v6 & 0xFFFFFFE3 | 8;
      goto LABEL_36;
    case 512:
      v16 = *(_DWORD *)v6 & 0xFFFFFFE3 | 4;
LABEL_36:
      *(_DWORD *)v6 = v16;
      break;
    case 768:
      *(_DWORD *)v6 &= 0xFFFFFFE3;
      break;
    default:
      break;
  }
  v17 = a6;
  *(_DWORD *)v6 ^= (unsigned int)&loc_1FFE0 & (*(_DWORD *)v6 ^ (32 * a4));
  *(_DWORD *)(v6 + 32) = *(_DWORD *)(v6 + 32) & 0xFFFFFFE0 | 3;
  *(double *)(v6 + 16) = *a5;
  *(_DWORD *)(v6 + 96) = *(_DWORD *)(v6 + 96) & 0xFFFFFFE0 | 3;
  *(double *)(v6 + 80) = *v17;
  sub_14E2C();
  sub_14941(a3, 0, 1u, &a1);
  v18 = a1;
  if ( (*(_BYTE *)(a1 + 8) & 0x10) != 0 )
    *v8 &= ~1u;
  if ( (*(_BYTE *)(v18 + 8) & 8) != 0 )
    *v8 &= ~4u;
  if ( (*(_BYTE *)(v18 + 8) & 4) != 0 )
    *v8 &= ~8u;
  if ( (*(_BYTE *)(v18 + 8) & 2) != 0 )
    *v8 &= ~0x10u;
  if ( (*(_BYTE *)(v18 + 8) & 1) != 0 )
    *v8 &= ~0x20u;
  v19 = *(_DWORD *)v18 & 3;
  if ( v19 == 0 )
  {
    *v8 &= 0xFFFFF3FF;
    goto LABEL_56;
  }
  v20 = v19 - 1;
  if ( v20 == 0 )
  {
    v22 = *v8 & 0xFFFFF3FF | 0x400;
    goto LABEL_54;
  }
  v21 = v20 - 1;
  if ( v21 == 0 )
  {
    v22 = *v8 & 0xFFFFF3FF | 0x800;
LABEL_54:
    *v8 = v22;
    goto LABEL_56;
  }
  if ( v21 == 1 )
    *((_BYTE *)v8 + 1) |= 0xCu;
LABEL_56:
  v23 = (*(_DWORD *)v18 >> 2) & 7;
  if ( v23 == 0 )
  {
    result = *v8 & 0xFFFFF0FF | 0x300;
    goto LABEL_62;
  }
  v24 = v23 - 1;
  if ( v24 == 0 )
  {
    result = *v8 & 0xFFFFF1FF | 0x200;
LABEL_62:
    *v8 = result;
    goto LABEL_63;
  }
  result = v24 - 1;
  if ( result == 0 )
    *v8 &= 0xFFFFF3FF;
LABEL_63:
  *v17 = *(double *)(v18 + 80);
  return result;
}

