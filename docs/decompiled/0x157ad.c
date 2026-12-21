// sub_157AD @ 0x157ad size 0x164
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
PCSZ __thiscall sub_157AD(void *this, PCSZ SourceString, unsigned int a3, __int64 a4)
{
  unsigned int v4; // ebx
  PCSZ result; // eax
  bool v6; // cf
  const char *v7; // eax
  unsigned int v8; // esi
  unsigned int v9; // edi
  unsigned int v10[2]; // [esp+Ch] [ebp-Ch] BYREF
  void *v11; // [esp+14h] [ebp-4h]

  v4 = a3;
  v11 = this;
  if ( dword_57368 == 0 )
    goto LABEL_6;
  if ( a3 > dword_57368 )
  {
    sub_27F27(SourceString, dword_57364, 4 * dword_57368);
    v4 = a3 - dword_57368;
    v6 = __CFADD__(dword_57368, (_DWORD)a4);
    LODWORD(a4) = dword_57368 + a4;
    v7 = &SourceString[4 * dword_57368];
    dword_57368 = 0;
    while ( 1 )
    {
      HIDWORD(a4) += v6;
      SourceString = v7;
LABEL_6:
      v8 = *(_DWORD *)dword_57370;
      if ( *(_DWORD *)dword_57370 == 0 )
      {
        v8 = *(_DWORD *)(dword_57374 + 4 * (++dword_5736C & 0x3F));
        if ( dword_5735C != 0 )
        {
          (*(void (__stdcall **)(void *, _DWORD, _DWORD, unsigned int *))(*(_DWORD *)v11 + 36))(
            v11,
            a4 + v8,
            (a4 + (unsigned __int64)v8) >> 32,
            v10);
          sub_1563C(v10[0], v10[1]);
        }
        sub_15B50(17, nullptr, 0);
      }
      if ( v8 >= v4 )
        break;
      sub_15B50(7, SourceString, v8);
      v4 -= v8;
      v6 = __CFADD__(v8, (_DWORD)a4);
      LODWORD(a4) = v8 + a4;
      v7 = &SourceString[4 * v8];
      *(_DWORD *)dword_57370 = 0;
    }
    if ( v8 == v4 )
    {
      result = (PCSZ)sub_15B50(7, SourceString, v8);
      *(_DWORD *)dword_57370 = 0;
    }
    else
    {
      v9 = (v4 + 15) & 0xFFFFFFF0;
      sub_27F48(dword_57360, 0, 4 * v9);
      sub_15B50(7, dword_57360, (v4 + 15) & 0xF0);
      sub_27F27(SourceString, dword_57360, 4 * v4);
      dword_57368 = v9 - v4;
      dword_57364 = (int)&dword_57360[4 * v4];
      *(_DWORD *)dword_57370 = v8 - v9;
      return dword_57360;
    }
  }
  else
  {
    result = (PCSZ)sub_27F27(SourceString, dword_57364, 4 * a3);
    dword_57368 -= a3;
    dword_57364 += 4 * a3;
  }
  return result;
}

