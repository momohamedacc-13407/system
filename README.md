# NOVA OS — IA-32 (32-bit)

نواة تعليمية مستقلة لمعمارية x86 32-bit، تستهدف الإقلاع التقليدي عبر BIOS باستخدام GRUB وMultiboot2.

## الحالة الحالية
- نقطة دخول 32-bit ومكدس النواة.
- إعداد GDT مبدئي.
- إخراج تسلسلي COM1.
- IDT ومعالجات استثناءات CPU أولية.
- فحص ELF32 ورأس Multiboot2.

هذه ليست نسخة نظام مكتمل ولا تحتوي حتى الآن على سطح مكتب أو نظام ملفات أو شبكة أو تعريفات أجهزة مكتملة.

## البناء على Linux
المتطلبات: GCC يدعم `-m32`، GNU binutils، Make، `grub-pc-bin`، `grub-common` و`xorriso`.

```sh
make clean all check
make iso
```

ينتج الملف `build/nova-ia32.iso`.

## البناء دون Linux على جهاز Windows 32-bit
راجع `docs/BUILD_ON_GITHUB_AR.md`. ملف GitHub Actions يبني ISO على خادم Ubuntu بعيدًا؛ لا يحتاج Windows إلى WSL2 أو QEMU.

## تشغيل تجريبي
يمكن اختبار ISO باستخدام QEMU على جهاز متوافق:

```sh
qemu-system-i386 -m 256M -cdrom build/nova-ia32.iso -boot d -serial stdio -no-reboot
```

الإقلاع الفعلي على جهاز قديم لم يتم التحقق منه بعد.
