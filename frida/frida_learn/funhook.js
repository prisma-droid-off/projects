// Frida Hooking Script.
// By @prisma_droid

// var definitions
var il2cpp;

// functions

const ShowResultMethod = 0x668df0;
const GetListStr = 0x668d78;
const GetListInt = 0x668d00;
const changeValueStringStatic = 0x668c34;
const ChangeValueStaticIntA = 0x668ba0;
const Start = 0x667d80;
const ShowResult = 0x667f14;
const ChangeA = 0x6684e8;
const changeB = 0x668518;
const ChangeStr = 0x668558;
const ChangeC = 0x6685ec;
const ChangeAr = 0x668620;
const ChangeListInt = 0x66869c;
const ChaneListStr = 0x668738;
const GetIntA = 0x668834;
const GetBoolB = 0x6688e8;
const GetStringStr = 0x66898c;
const GetFloatC = 0x668a1c;
const GetArrayInt = 0x668ad8;

//getBaseAddr in loop (setInterval)
function getBaseAddr(callback) {
  var i = setInterval(function () {
    var addr = Process.findModuleByName("libil2cpp.so").base;
    console.log("base_adress found: ", addr);
    if (addr) {
      clearInterval(i);
      callback(+addr);
    }
  }, 0);
}

//Main Function
Java.perform(function () {
  getBaseAddr(function (base) {
    il2cpp = ptr(base);
    // hookGetA();
    hookGetIntArray();
  });
});

function hookGetA() {
  Interceptor.attach(il2cpp.add(GetIntA), {
    onEnter: function (args) {
      console.log("GetIntA is calling");
      args[1] = ptr(99999);
      this.val = args[1].toInt32();
      console.log("GetA value = ", this.val);
    },
    onLeave: function (ret_val) {
      // console.log("Onleave value = ", this.val);
      ret_val.replace(69);
      var money = ret_val.toInt32();
      console.log("return value = ", money);
      return ret_val;
    },
  });
}

function hookGetIntArray() {
  Interceptor.attach(il2cpp.add(GetArrayInt), {
    onEnter: function (args) {
      console.log("GetArrayInt is calling");
    },
    onLeave: function (ret_val) {
      console.log("GetArrayInt was called");
      this.val = args[1];
      var ar = this.val;

      console.log("Array Length =", ar.add(0x18).readInt());
      console.log("Value One =", ar.add(0x20).readInt());
      console.log("Value Two =", ar.add(0x24).readInt());
      console.log("Value Three =", ar.add(0x28).readInt());

      ar.add(0x20).writeInt(99);
    },
  });
}
