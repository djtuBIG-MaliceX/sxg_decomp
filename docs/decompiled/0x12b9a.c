// sub_12B9A @ 0x12b9a size 0xd3
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_12B9A(int *this, _DWORD *a2)
{
  _DWORD *v4; // esi
  unsigned int v5; // ecx
  int v6; // eax
  long double v7; // st7
  struct _KFLOATING_SAVE FloatSave; // [esp+8h] [ebp-40h] BYREF
  NTSTATUS v10; // [esp+28h] [ebp-20h]
  _BYTE v11[8]; // [esp+2Ch] [ebp-1Ch] BYREF
  int v12; // [esp+34h] [ebp-14h]
  unsigned int v13; // [esp+38h] [ebp-10h]
  unsigned int v14; // [esp+3Ch] [ebp-Ch]
  unsigned int v15; // [esp+40h] [ebp-8h]
  int v16; // [esp+50h] [ebp+8h]

  v10 = KeSaveFloatingPointState(&FloatSave);
  v16 = sub_12908(a2, 0x1Cu, 2);
  if ( v16 >= 0 )
  {
    v4 = (_DWORD *)a2[8];
    sub_10912(*(this + 10), v11);
    v5 = v13;
    if ( v13 != 0 )
      v6 = v14 / v13;
    else
      v6 = 0;
    v4[3] = 10 * v6;
    v4[1] = v5;
    v4[2] = 10 * v14;
    v4[4] = v12;
    *v4 = 15;
    if ( v15 != 0 )
      v7 = __FYL2X__((double)v15 * 0.000030517578125, 0.3010299956639811952) * 20.0;
    else
      v7 = -96.0;
    v4[6] = (__int64)v7;
    *v4 = 31;
    a2[7] = 28;
  }
  if ( v10 >= 0 )
    KeRestoreFloatingPointState(&FloatSave);
  return v16;
}

