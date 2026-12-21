// sub_364C8 @ 0x364c8 size 0x61
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __usercall sub_364C8@<ax>(int a1@<eax>, int a2@<ecx>, int a3@<esi>)
{
  int v3; // edi
  int v4; // eax
  __int16 v5; // dx
  int v6; // eax
  unsigned __int16 v7; // dx
  bool v8; // cc

  LOWORD(a1) = (unsigned __int8)a1;
  v3 = *(_DWORD *)(a3 + 36);
  v4 = a1 - 64;
  if ( (_WORD)v4 != 0 )
    v5 = sub_3630C(*(unsigned __int8 *)(a3 + 85), a2, *(_BYTE *)(a3 + 85), v4);
  else
    v5 = 0;
  if ( *(_BYTE *)(v3 + 100) == 64 )
    LOWORD(v6) = 0;
  else
    LOWORD(v6) = sub_36393(*(unsigned __int8 *)(v3 + 100) - 64, *(_BYTE *)(a3 + 85));
  v7 = v6 + v5;
  v8 = *(_WORD *)(a3 + 60) <= v7;
  *(_WORD *)(a3 + 62) = v7;
  if ( !v8 )
  {
    v6 = *(unsigned __int16 *)(a3 + 64);
    if ( (_WORD)v6 != 0x8000 )
    {
      v6 = -v6;
      *(_WORD *)(a3 + 64) = v6;
    }
  }
  return v6;
}

