// sub_15AA7 @ 0x15aa7 size 0x99
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_15AA7@<eax>(char *a1@<eax>)
{
  int v2; // ebx
  _DWORD *v3; // eax
  int v5; // [esp+8h] [ebp-8h] BYREF
  PVOID P; // [esp+Ch] [ebp-4h] BYREF

  v2 = 0;
  if ( sub_28093(L"sxgmasys.tbl", (int)&P, (int)&v5) >= 0 )
  {
    sub_15D77((char *)P + 16);
    v2 = sub_15DC7((char *)P + 16);
    if ( v2 != 0 && (v2 = sub_15959((_BYTE *)P + 16)) != 0 && (v2 = sub_159D6((int)P + 16)) != 0 )
    {
      v3 = P;
      if ( a1 != nullptr )
        qmemcpy(a1, (char *)P + 16, 92);
      unk_5737C = v3[5];
      unk_57380 = v3[6];
      unk_57384 = v3[7];
      unk_57388 = v3[8];
      byte_5738C = *((_BYTE *)v3 + 60);
    }
    else
    {
      v3 = P;
    }
    ExFreePool(v3);
  }
  return v2;
}

