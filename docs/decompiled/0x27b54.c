// sub_27B54 @ 0x27b54 size 0x6a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned int __usercall sub_27B54@<eax>(const void *a1@<eax>)
{
  int v1; // esi
  int v3; // esi
  char v4[100]; // [esp+8h] [ebp-74h] BYREF
  struct _UNICODE_STRING UnicodeString; // [esp+6Ch] [ebp-10h] BYREF
  int v6; // [esp+74h] [ebp-8h] BYREF
  PVOID P; // [esp+78h] [ebp-4h] BYREF

  qmemcpy(v4, a1, sizeof(v4));
  sub_27FEF(&UnicodeString, &v4[16]);
  v1 = sub_28093(UnicodeString.Buffer, (int)&P, (int)&v6);
  RtlFreeUnicodeString(&UnicodeString);
  if ( v1 < 0 )
    return v1;
  v3 = sub_15EE8(30, P, v6);
  ExFreePool(P);
  return v3 != 0 ? 0xC000009A : 0;
}

