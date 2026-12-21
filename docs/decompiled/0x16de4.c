// sub_16DE4 @ 0x16de4 size 0x538
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_16DE4(int a1, int a2, unsigned int a3)
{
  int v5; // edx
  unsigned int v6; // eax
  int v7; // ecx
  int v8; // esi
  int v9; // edi
  unsigned int v10; // eax
  unsigned int v11; // eax
  unsigned int v12; // eax
  unsigned int v13; // eax
  unsigned int v14; // eax
  int v15; // esi
  int v16; // eax
  int v17; // eax
  char v18; // dl
  unsigned int v19; // eax
  unsigned int v20; // eax
  unsigned int v21; // eax
  unsigned int v22; // eax
  _DWORD *v23; // eax
  int v24; // ecx
  int v25; // eax
  int v26; // ecx
  int v27; // eax
  unsigned int v28; // eax
  unsigned int v29; // eax
  unsigned int v30; // eax
  unsigned int v31; // eax
  unsigned int v32; // eax
  unsigned int v33; // eax
  unsigned int v34; // eax
  _DWORD *v35; // esi
  int v36; // edi
  int v37; // edx
  int v38; // edi
  _DWORD *v39; // esi
  unsigned int v40; // [esp+Ch] [ebp+8h]

  if ( a1 == 0 )
    return 5;
  v5 = (unsigned __int16)a2 >> 12;
  v6 = a2 & 0xFFFF0FFF;
  if ( (a2 & 0xFFFF0FFF) == 0 )
    return 0;
  switch ( v6 )
  {
    case 1u:
      *(int *)((char *)&dword_6E030[v5] + a1) = a3;
      return 0;
    case 8u:
      v37 = 32 * v5;
      v38 = v37;
      if ( a3 != 0 )
      {
        v39 = (_DWORD *)((char *)&unk_6C034 + 8 * v37 + a1);
        do
        {
          if ( (a3 & 1) != 0 )
          {
            *v39 = *(int *)((char *)&dword_6E0E4 + a1);
            sub_16B05(a1, v38);
          }
          a3 >>= 1;
          ++v38;
          v39 += 2;
        }
        while ( a3 != 0 );
      }
      return 0;
    case 0x80000000:
      v35 = (_DWORD *)(a3 + 4);
      if ( *(_DWORD *)a3 != 0 )
      {
        v36 = *(_DWORD *)a3;
        do
        {
          sub_16DE4(a1, *v35, v35[1]);
          v35 += 2;
          --v36;
        }
        while ( v36 != 0 );
      }
      return 0;
    default:
      break;
  }
  v7 = (v6 >> 1) & 0x1F;
  v8 = v7 + 32 * v5;
  v9 = *(int *)((char *)&dword_6B030[v8] + a1);
  v10 = a2 & 0xFFFF0FC1;
  if ( (a2 & 0xFFFF0FC1) > 0x540 )
  {
    if ( v10 > 0x600 )
    {
      v32 = v10 - 1600;
      if ( v32 != 0 )
      {
        v33 = v32 - 64;
        if ( v33 != 0 )
        {
          v34 = v33 - 64;
          if ( v34 != 0 )
          {
            if ( v34 == 448 )
              *(int *)((char *)&dword_6C030[2 * v8] + a1) = a3;
          }
          else
          {
            *(_DWORD *)(v9 + 324) = a3;
          }
        }
        else
        {
          *(_DWORD *)(v9 + 340) = (unsigned __int16)a3;
          sub_16CDE(a1, (_DWORD *)v9);
        }
      }
      else
      {
        *(_DWORD *)(v9 + 328) = a3;
      }
      return 0;
    }
    if ( v10 == 1536 )
    {
      *(_BYTE *)(v9 + 25) &= ~2u;
      if ( (a3 & 0x80u) == 0 )
        *(_DWORD *)(v9 + 24) |= 0x200u;
      *(_DWORD *)(v9 + 52) = (a3 & 0x3F) << 9;
      return 0;
    }
    v28 = v10 - 1345;
    if ( v28 == 0 )
    {
      *(_DWORD *)(v9 + 108) = 8 * (unsigned __int8)a3;
      return 0;
    }
    v29 = v28 - 63;
    if ( v29 == 0 )
    {
      *(_DWORD *)(v9 + 112) = 8 * (unsigned __int8)a3;
      return 0;
    }
    v30 = v29 - 1;
    if ( v30 == 0 )
    {
      *(_DWORD *)(v9 + 116) = 8 * (unsigned __int8)a3;
      return 0;
    }
    v31 = v30 - 63;
    if ( v31 != 0 )
    {
      if ( v31 != 1 )
        return 0;
      *(_DWORD *)(v9 + 248) = 8 * ((a3 >> 2) & 0x3C);
      *(_DWORD *)(v9 + 252) = 32 * (a3 & 0xF);
    }
    else
    {
      *(_DWORD *)(v9 + 244) = 8 * (unsigned __int8)a3;
    }
    goto LABEL_53;
  }
  if ( v10 == 1344 )
  {
    *(_DWORD *)(v9 + 104) = 8 * (unsigned __int8)a3;
    return 0;
  }
  if ( v10 > 0x480 )
  {
    v19 = v10 - 1153;
    if ( v19 == 0 )
    {
      *(_DWORD *)(v9 + 344) = (unsigned __int8)a3;
      sub_16CDE(a1, (_DWORD *)v9);
      goto LABEL_17;
    }
    v20 = v19 - 63;
    if ( v20 == 0 )
    {
      *(_DWORD *)(v9 + 332) = (unsigned __int8)a3;
      return 0;
    }
    v21 = v20 - 1;
    if ( v21 != 0 )
    {
      v22 = v21 - 63;
      if ( v22 != 0 )
      {
        if ( v22 != 1 )
          return 0;
        *(_DWORD *)(v9 + 280) = (unsigned __int8)a3 << 19;
      }
      else
      {
        v40 = a3 & 0x7F;
        *(_DWORD *)(v9 + 292) = *(int *)((char *)&dword_6E0DC + a1) * dword_47CC0[v40];
        if ( (a3 & 0x80u) == 0 || ((1 << v7) & *(int *)((char *)&dword_6E070[v5] + a1)) == 0 )
          return 0;
        if ( (a3 & 0x100) != 0 || v40 >= 0x60 )
        {
          sub_16D60(a1, v7 + 32 * v5);
          return 0;
        }
        v23 = *(_DWORD **)((char *)&dword_6B030[v8] + a1);
        v24 = v23[16];
        v23[6] |= 0x20u;
        v23[69] = v24;
        v23[72] = 134152192;
      }
    }
    else
    {
      v25 = *(_DWORD *)(v9 + 332);
      *(_DWORD *)(v9 + 336) &= 0xFFFFFFFC;
      v26 = *(_DWORD *)(v9 + 336);
      if ( (v25 & 0x80u) == 0 )
      {
        v27 = v25 & 0x7F;
        if ( (_BYTE)a3 != 0 )
        {
          *(_DWORD *)(v9 + 288) = *(int *)((char *)&dword_6E0DC + a1) * dword_47CC0[v27];
          *(_DWORD *)(v9 + 332) = 0;
          *(_DWORD *)(v9 + 276) = (unsigned __int8)a3 << 19;
        }
        else
        {
          *(_DWORD *)(v9 + 336) = v26 | 2;
          *(_DWORD *)(v9 + 288) = *(int *)((char *)&dword_6E0DC + a1) * dword_47CC0[v27];
          *(_DWORD *)(v9 + 276) = 0;
          *(_DWORD *)(v9 + 332) = 67043328;
        }
      }
      else
      {
        *(_DWORD *)(v9 + 336) = v26 | 1;
        *(_DWORD *)(v9 + 288) = *(int *)((char *)&dword_6E0DC + a1) * dword_47EC0[v25 & 0x7F];
        *(_DWORD *)(v9 + 276) = 0;
        *(_DWORD *)(v9 + 332) = (unsigned __int8)a3 << 19;
      }
    }
LABEL_53:
    sub_16858(a1, v8);
    return 0;
  }
  if ( v10 == 1152 )
  {
    *(_DWORD *)(v9 + 300) = *(int *)((char *)&dword_6E0DC + a1) * dword_47D40[a3 & 0x3F];
    if ( (a3 & 0x40) != 0 )
    {
      *(_DWORD *)(v9 + 24) |= 0x80u;
      *(_DWORD *)(v9 + 304) = &unk_480D0;
      *(_DWORD *)(v9 + 308) = &unk_480F0;
    }
    else
    {
      *(_BYTE *)(v9 + 24) &= ~0x80u;
      *(_DWORD *)(v9 + 304) = &unk_480C0;
      *(_DWORD *)(v9 + 308) = &unk_480E0;
    }
    sub_167E8(v9);
    sub_16824((_DWORD *)v9, v18 & 0x80);
    return 0;
  }
  v11 = v10 - 256;
  if ( v11 == 0 )
  {
    *(_DWORD *)(v9 + 40) = a3 & 0x7FFF;
    return 0;
  }
  v12 = v11 - 64;
  if ( v12 == 0 )
  {
    *(_DWORD *)(v9 + 320) = a3;
    return 0;
  }
  v13 = v12 - 704;
  if ( v13 == 0 )
  {
    *(_DWORD *)(v9 + 72) = a3 & 0x7FF;
    v15 = (unsigned __int16)a3 >> 11;
    v16 = (a3 & 0x7FF) + *(int *)((char *)&dword_6E0E0 + a1);
    *(_DWORD *)(v9 + 72) = v16;
    if ( v16 > 2047 )
      *(_DWORD *)(v9 + 72) = 2047;
    if ( *(int *)(v9 + 72) >= 1920 && (unsigned __int16)((unsigned __int16)a3 >> 11) < 4u )
      *(_DWORD *)(v9 + 72) = 1920;
    v17 = *(_DWORD *)(v9 + 72);
    if ( v17 != 0 )
      *(_DWORD *)(v9 + 72) = (v17 | 0x800) << 15;
    sub_162F9((float *)(v9 + 124), v15);
    *(_BYTE *)(v9 + 25) &= ~0x40u;
    if ( v15 == 4 )
      *(_DWORD *)(v9 + 24) |= 0x4000u;
    return 0;
  }
  v14 = v13 - 64;
  if ( v14 == 0 )
  {
    *(_BYTE *)(v9 + 25) &= ~4u;
    if ( (a3 & 0x80u) != 0 )
      *(_DWORD *)(v9 + 24) |= 0x400u;
    *(_DWORD *)(v9 + 260) = *(int *)((char *)&dword_6E0DC + a1) * dword_47CC0[a3];
    return 0;
  }
  if ( v14 == 1 )
  {
    *(_DWORD *)(v9 + 352) = 4 * (a3 & 0xE0);
    *(_DWORD *)(v9 + 348) = 32 * (a3 & 0x1F);
    sub_167E8(v9);
LABEL_17:
    sub_16824((_DWORD *)v9, 0);
  }
  return 0;
}

