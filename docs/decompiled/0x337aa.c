// sub_337AA @ 0x337aa size 0x40
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_337AA@<eax>(int result@<eax>, unsigned __int8 a2@<dl>)
{
  char v2; // cl

  v2 = *(_BYTE *)(result + 182);
  if ( (v2 & 2) != 0 )
    *(_WORD *)(result + 186) = a2 + ((*(unsigned __int8 *)(result + 184) - 64) << 7);
  *(_BYTE *)(result + 182) = v2 | 1;
  *(_BYTE *)(result + 185) = a2;
  *(_BYTE *)(result + 181) = a2;
  return result;
}

