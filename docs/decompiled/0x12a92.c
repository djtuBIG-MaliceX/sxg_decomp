// sub_12A92 @ 0x12a92 size 0x108
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_12A92(int this, int a2)
{
  int result; // eax
  _DWORD *v4; // esi
  unsigned int v5; // ecx
  unsigned int v6; // ecx
  int v7; // ecx
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // [esp+8h] [ebp-4h]

  result = sub_12908((_DWORD *)a2, 0x1Cu, 2);
  v11 = result;
  if ( result >= 0 )
  {
    if ( *(_DWORD *)(a2 + 20) >= 0x1Cu )
    {
      qmemcpy(*(void **)(a2 + 32), *(const void **)(a2 + 24), 28);
      v4 = *(_DWORD **)(a2 + 32);
      if ( (*v4 & 1) != 0 )
      {
        v5 = v4[1];
        if ( v5 <= 0x3E8 )
        {
          if ( v5 == 0 )
            v4[1] = 1;
        }
        else
        {
          v4[1] = 1000;
        }
      }
      else
      {
        v4[1] = 32;
      }
      if ( (*(_BYTE *)v4 & 2) != 0 )
      {
        v6 = v4[2];
        if ( v6 <= 0x3E8 )
        {
          if ( v6 == 0 )
            v4[2] = 1;
        }
        else
        {
          v4[2] = 1000;
        }
      }
      else
      {
        v4[2] = 32;
      }
      v7 = *v4;
      v8 = *(_DWORD *)(this + 56);
      if ( (*v4 & 4) == 0 || v4[3] != v8 )
        v4[3] = v8;
      v9 = *(_DWORD *)(this + 60);
      if ( (v7 & 8) == 0 || v4[4] != v9 )
        v4[4] = v9;
      v10 = *(_DWORD *)(this + 68);
      v4[5] = 0;
      v4[6] = v10;
      qmemcpy((void *)(this + 44), v4, 28);
      if ( sub_10FAA(*(_DWORD *)(this + 40), *(_DWORD *)(this + 52), *(_DWORD *)(this + 48)) < 0 )
        v11 = -1073741823;
      else
        sub_108CA(*(int **)(this + 40), *(_DWORD *)(this + 76) + *(_DWORD *)(this + 80));
      result = v11;
      if ( v11 < 0 )
        *(_DWORD *)(a2 + 28) = 0;
      else
        *(_DWORD *)(a2 + 28) = 28;
    }
    else
    {
      *(_DWORD *)(a2 + 28) = 0;
      return -1073741789;
    }
  }
  return result;
}

