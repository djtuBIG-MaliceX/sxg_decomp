// sub_337EA @ 0x337ea size 0x58
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_337EA@<eax>(int result@<eax>, unsigned __int8 a2@<bl>)
{
  char v2; // dl
  __int16 v3; // cx

  v2 = *(_BYTE *)(result + 182);
  if ( (v2 & 1) != 0 )
    v3 = (a2 << 7) + *(unsigned __int8 *)(result + 185);
  else
    v3 = a2 << 7;
  *(_BYTE *)(result + 185) = 0;
  *(_BYTE *)(result + 181) = 0;
  *(_WORD *)(result + 186) = v3 - 0x2000;
  *(_BYTE *)(result + 182) = v2 | 2;
  *(_BYTE *)(result + 184) = a2;
  *(_BYTE *)(result + 180) = a2;
  return result;
}

