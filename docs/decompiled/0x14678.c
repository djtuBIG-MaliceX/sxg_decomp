// __87except @ 0x14678 size 0xdd
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __cdecl _87except(int a1, int a2, unsigned __int16 *a3)
{
  int v3; // ecx
  bool v4; // zf
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // ebx
  int result; // eax
  int v13; // [esp-4h] [ebp-84h]
  int v14; // [esp+Ch] [ebp-74h] BYREF
  char v15[48]; // [esp+10h] [ebp-70h] BYREF
  double v16; // [esp+40h] [ebp-40h]
  unsigned int v17; // [esp+50h] [ebp-30h]

  v3 = *a3;
  v5 = *(_DWORD *)a2 - 1;
  v4 = *(_DWORD *)a2 == 1;
  v14 = v3;
  if ( !v4 )
  {
    v6 = v5 - 1;
    if ( v6 == 0 )
    {
      v13 = 4;
      goto LABEL_14;
    }
    v7 = v6 - 1;
    if ( v7 == 0 )
    {
      v13 = 17;
      goto LABEL_14;
    }
    v8 = v7 - 1;
    if ( v8 == 0 )
    {
      v13 = 18;
      goto LABEL_14;
    }
    v9 = v8 - 1;
    if ( v9 != 0 )
    {
      v10 = v9 - 2;
      if ( v10 == 0 )
      {
        *(_DWORD *)a2 = 1;
        goto LABEL_21;
      }
      if ( v10 == 1 )
      {
        v13 = 16;
        goto LABEL_14;
      }
LABEL_21:
      _ctrlfp(v14, 0xFFFF);
      if ( *(_DWORD *)a2 == 8 )
        return sub_14DF9(*(_DWORD *)a2);
      if ( dword_56ED0 != 0 )
        return sub_14DF9(*(_DWORD *)a2);
      result = sub_15911(a2);
      if ( result == 0 )
        return sub_14DF9(*(_DWORD *)a2);
      return result;
    }
  }
  v13 = 8;
LABEL_14:
  v11 = v13;
  if ( _handle_exc(v13, a2 + 24, v3) == 0 )
  {
    if ( a1 == 16 || a1 == 22 || a1 == 29 )
    {
      v16 = *(double *)(a2 + 16);
      v17 = v17 & 0xFFFFFFE0 | 3;
    }
    else
    {
      v17 &= ~1u;
    }
    sub_14996(v15, &v14, v11, a1, a2 + 8, a2 + 24);
  }
  goto LABEL_21;
}

