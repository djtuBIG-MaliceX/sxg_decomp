// sub_3A483 @ 0x3a483 size 0x75
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __usercall sub_3A483@<ax>(_BYTE *a1@<eax>, _BYTE *a2@<ecx>)
{
  char v3; // cl
  unsigned __int8 v4; // al

  if ( a1[204] == 1 || a1[96] != 0 )
  {
    v3 = a1[213];
    a2[13] = a1[200] != a1[3] || v3 == 0;
    if ( a1[204] != 1 || v3 != 0 || (a1[218] & 1) != 0 )
      v4 = sub_3A15A(a1[203], (int)a2, (int)a1);
    else
      v4 = a1[193];
    a2[11] = v4;
    a2[12] = *a2;
    LOWORD(a1) = sub_36CB1(a2);
    a2[10] = (_BYTE)a1;
  }
  else
  {
    a2[10] = 0;
  }
  return (__int16)a1;
}

