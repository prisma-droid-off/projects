var il2cpp = null;

//getBaseAddr in loop (setInterval)
function getBaseAddr(callback) {
  var i = setInterval(function () {
    var addr = Process.findModuleByName("libil2cpp.so").base;
    // ensureInitialized(addr);
    if (addr) {
      clearInterval(i);
      console.log("base_adress found: ", addr);
      callback(+addr);
    }
  }, 12000);
}

//Main Function
Java.perform(function () {
  getBaseAddr(function (base) {
    il2cpp = ptr(base);
    offsetTester();
  });
});

// public System.Void DailyRewardDayAdvance(); // 0x1FD7EF0

function offsetTester() {
  var dummybutton = true
// const origRewardDay = new NativeFunction(addr, "void", ["pointer"]);
/*
  Interceptor.replace(
    addr,
    new NativeCallback(
      function (instance){
        console.log("[+] Advanced Rewarded Day!");
        origRewardDay(instance);
      },
      "void", ["pointer"]));
*/
  var Update = il2cpp.add("0x1F5EAA8"); // MotorCycle
  Interceptor.attach(Update, {
    onEnter: function (args) {
      this.instance = args[0]
      // fields
      var isSnowing = this.instance.add(0x471);
      var instaCrash = this.instance.add(0x4a);
      var newCrash = this.instance.add(0x28);
      var godMode = this.instance.add(0x58);
      var carPark = this.instance.add(0x4c);
      var humanFatality = this.instance.add(0x264);
      var playerCrash = this.instance.add(0x25d);
      if (this.instance != null) {
        // isSnowing.writeUInt(1);
        // humanFatality.writeUInt(0);
        // playerCrash.writeUInt(0);
        // instaCrash.writeUInt(0);
        // godMode.writeUInt(1);
        // newCrash.writeUInt();
        // console.log("isSnowing value: ",isSnowing.readUInt());
      }
    },
  });
  var Update = il2cpp.add("0x1FD8ABC"); // GameManager
  Interceptor.attach(Update, {
    onEnter: function (args) {
      this.instance = args[0]
      // Interceptor.replace(
      //   cgo,
      //   new NativeCallback(
      //     function (instance, value) {
      //       console.log(" CurrencyGive was called");
      //       CurrencyGive(instance, 0);
      //     },
      //     "void",
      //     ["pointer", "int"],
      //   ),
      // );
      if (this.instance != null && dummybutton) {
         var value = -2000;
         new NativeFunction(il2cpp.add("0x1FD47E4"), "void", ["pointer", "int"])(this.instance, value);
         console.log(` [+] money was added! ${value}`);
         dummybutton = false;
      } // CurrencyGive(this.instance, 0);
    },
  });
}

/*
function replaceSm() {
  const setMoneyAddr = il2cpp.add(0xe47c50);
  const originalSetMoney = new NativeFunction(setMoneyAddr, "void", [
    "pointer",
    "int",
  ]);
  Interceptor.replace(
    setMoneyAddr,
    new NativeCallback(
      function (instance, value) {
        console.log(
          `[+] SetMoney intercepted! Original value passed: ${value}`,
        );
        originalSetMoney(instance, 0);
      },
      "void",
      ["pointer", "int"],
    ),
  );
}
*/
