// my first frida program by @prisma_droid

function awaitForCondition(callback) {
  var i = setInterval(function () {
    var addr = Process.findModuleByName("libil2cpp.so").base;
    console.log("Adress found! :", addr);
    if (addr) {
      clearInterval(i);
      callback(+addr);
    }
  }, 0);
}

var il2cpp = null;

Java.perform(function () {
  awaitForCondition(function (base) {
    il2cpp = ptr(base);
    //readFieldInt();
    //readFieldBool();
    readFieldString();
    readFieldFloat();
    readFieldAr();
  });
});

function readFieldInt() {
  //can be either 0x0 or 0x
  Interceptor.attach(il2cpp.add(0x667f14), {
    onEnter(args) {
      console.log("showresult is called.");
      this.instance = args[0];
      var a = this.instance.add(0x18);
      //console.log("field a =", a.readInt());
      //console.log(a.readByteArray(20));
      a.writeInt(1377);
    },
    onLeave(retval) {
      console.log("showresult() was called.");
    },
  });
}

function readFieldBool() {
  //can be either 0x0 or 0x
  Interceptor.attach(il2cpp.add(0x667f14), {
    onEnter(args) {
      console.log("showresult is called.");
      this.instance = args[0]; // can be int as well
      var b = this.instance.add(0x1c);
      //console.log("field b: ", b.readU8());
      b.writeU8(0);
      //console.log("field a =", a.readInt());
      //console.log(a.readByteArray(20));
      //a.writeInt(1377);
    },
  });
}

function readFieldString() {
  //can be either 0x0 or 0x
  Interceptor.attach(il2cpp.add(0x667f14), {
    onEnter(args) {
      console.log("showresult is called.");
      this.instance = args[0];
      var str = this.instance.add(0x20).readPointer().add(0x14);
      //console.log(str.readByteArray(100));
      console.log("string value: ", str.readUtf16String());
      str.writeUtf16String("@prisma_droid .");
    },
  });
}

function readFieldFloat() {
  //can be either 0x0 or 0x
  Interceptor.attach(il2cpp.add(0x667f14), {
    onEnter(args) {
      console.log("showresult is called.");
      this.instance = args[0];
      var c = this.instance.add(0x28);
      console.log("float value: ", c.readFloat());
      c.writeFloat(9999999);
    },
  });
}

function readFieldAr() {
  //can be either 0x0 or 0x
  Interceptor.attach(il2cpp.add(0x667f14), {
    onEnter(args) {
      console.log("showresult is called.");
      this.instance = args[0];
      var ar = this.instance.add(0x30).readPointer();
      console.log("array size: ", ar.add(0x18).readInt());
      console.log(ar.readByteArray(100));
      ar.add(0x20).writeInt(69);
      ar.add(0x24).writeInt(69);
      ar.add(0x28).writeInt(69);
    },
  });
}
