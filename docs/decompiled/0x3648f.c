// sub_3648F @ 0x3648f size 0x39
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __usercall sub_3648F@<ax>(int a1@<eax>, int a2@<ecx>, int a3@<esi>)
{
  int v3; // eax
  int v4; // eax
  bool v5; // cc

  LOWORD(a1) = (unsigned __int8)a1;
  v3 = a1 - 64;
  if ( (_WORD)v3 != 0 )
    LOWORD(v4) = sub_3630C(*(unsigned __int8 *)(a3 + 85), a2, *(_BYTE *)(a3 + 85), v3);
  else
    LOWORD(v4) = 0;
  v5 = *(_WORD *)(a3 + 60) <= (unsigned __int16)v4;
  *(_WORD *)(a3 + 62) = v4;
  if ( !v5 )
  {
    v4 = *(unsigned __int16 *)(a3 + 64);
    if ( (_WORD)v4 != 0x8000 )
    {
      v4 = -v4;
      *(_WORD *)(a3 + 64) = v4;
    }
  }
  return v4;
}

