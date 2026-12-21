// sub_1312A @ 0x1312a size 0x212
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_1312A(int this, int a2)
{
  int v4; // eax
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // ebx
  int v12; // edi
  int v13; // eax
  unsigned int *v14; // eax
  unsigned int v15; // ecx
  unsigned int v16; // eax
  int v17; // ecx
  int v19; // [esp+Ch] [ebp-10h] BYREF
  __int64 v20; // [esp+14h] [ebp-8h] BYREF
  int v21; // [esp+24h] [ebp+8h]

  if ( (*(_BYTE *)(a2 + 17) & 2) != 0 )
  {
    v4 = sub_12E28(a2);
LABEL_3:
    v21 = v4;
    goto LABEL_44;
  }
  v5 = *(_DWORD *)(*(_DWORD *)(a2 + 12) + 4);
  if ( v5 == 0 )
  {
    v21 = sub_12908((_DWORD *)a2, 4u, 0);
    if ( v21 < 0 )
      goto LABEL_44;
    v14 = *(unsigned int **)(a2 + 32);
    if ( (*(_BYTE *)(a2 + 16) & 1) != 0 )
    {
      *(_DWORD *)(a2 + 28) = 4;
      v15 = *(_DWORD *)(this + 76);
      goto LABEL_37;
    }
    v16 = *v14;
    v17 = *(_DWORD *)(this + 80);
    *(_DWORD *)(this + 76) = v16;
    goto LABEL_43;
  }
  v6 = v5 - 1;
  if ( v6 == 0 )
  {
    v21 = sub_12908((_DWORD *)a2, 4u, 0);
    if ( v21 < 0 )
      goto LABEL_44;
    v14 = *(unsigned int **)(a2 + 32);
    if ( (*(_BYTE *)(a2 + 16) & 1) != 0 )
    {
      *(_DWORD *)(a2 + 28) = 4;
      v15 = *(_DWORD *)(this + 80);
      goto LABEL_37;
    }
    v16 = *v14;
    v17 = *(_DWORD *)(this + 76);
    *(_DWORD *)(this + 80) = v16;
LABEL_43:
    sub_108CA(*(int **)(this + 40), v16 + v17);
    goto LABEL_44;
  }
  v7 = v6 - 2;
  if ( v7 == 0 )
  {
    v4 = sub_12A92(this, a2);
    goto LABEL_3;
  }
  v8 = v7 - 1;
  if ( v8 == 0 )
  {
    v21 = sub_12908((_DWORD *)a2, 4u, 0);
    if ( v21 < 0 )
      goto LABEL_44;
    v14 = *(unsigned int **)(a2 + 32);
    if ( (*(_BYTE *)(a2 + 16) & 1) == 0 )
    {
      if ( sub_10AF6(*(_DWORD *)(this + 40), *v14) >= 0 )
      {
        *(_DWORD *)(this + 52) = **(_DWORD **)(a2 + 32);
        goto LABEL_44;
      }
      goto LABEL_31;
    }
    *(_DWORD *)(a2 + 28) = 4;
    v15 = *(_DWORD *)(this + 52);
LABEL_37:
    *v14 = v15;
    goto LABEL_44;
  }
  v9 = v8 - 1;
  if ( v9 != 0 )
  {
    v10 = v9 - 1;
    if ( v10 != 0 )
    {
      if ( v10 == 1 )
      {
        v4 = sub_12B9A((int *)this, (_DWORD *)a2);
        goto LABEL_3;
      }
LABEL_31:
      v21 = -1073741823;
LABEL_46:
      *(_DWORD *)(a2 + 28) = 0;
      return v21;
    }
    v11 = 8;
    v21 = sub_12908((_DWORD *)a2, 8u, 2);
    if ( v21 < 0 )
      goto LABEL_44;
    if ( (*(int (__stdcall **)(int, _DWORD, _DWORD, __int64 *))(*(_DWORD *)this + 36))(
           this,
           *(_DWORD *)(this + 128),
           *(_DWORD *)(this + 132),
           &v20) >= 0 )
    {
      v12 = *(_DWORD *)(this + 36);
      if ( v12 != 0 )
        (*(void (__stdcall **)(int, int *))(*(_DWORD *)v12 + 12))(v12, &v19);
      *(_QWORD *)*(_DWORD *)(a2 + 32) = v20;
      goto LABEL_17;
    }
    goto LABEL_26;
  }
  v11 = 4;
  v21 = sub_12908((_DWORD *)a2, 4u, 0);
  if ( v21 >= 0 )
  {
    if ( *(_DWORD *)(a2 + 20) < 8u )
    {
      *(_DWORD *)(a2 + 28) = 0;
      v21 = -1073741789;
    }
    if ( v21 >= 0 )
    {
      v13 = *(_DWORD *)(a2 + 24);
      if ( (*(_BYTE *)(a2 + 16) & 1) != 0 )
      {
        if ( sub_10A9E(*(_DWORD **)(this + 40), *(_DWORD *)v13, *(_DWORD *)(v13 + 4), *(_DWORD **)(a2 + 32)) < 0 )
        {
          *(_DWORD *)(a2 + 28) = 0;
          goto LABEL_31;
        }
LABEL_17:
        *(_DWORD *)(a2 + 28) = v11;
        goto LABEL_44;
      }
      if ( sub_10A46(*(_DWORD **)(this + 40), *(_DWORD *)v13, *(_DWORD *)(v13 + 4), **(_DWORD **)(a2 + 32)) >= 0 )
        goto LABEL_44;
LABEL_26:
      v21 = -1073741823;
    }
  }
LABEL_44:
  if ( v21 == -1073741823 || v21 == -1073741811 )
    goto LABEL_46;
  return v21;
}

