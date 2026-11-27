// random trash game i found agent_rush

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
    hookGetCoin();
    hookNoAds();
    hookAddMoney();
  });
});

function hookNoAds() {
  Interceptor.attach(il2cpp.add(0x2508660), {
    OnEnter() {
      console.log("claim_item was called");
    },
  });
}

function hookGetCoin() {
  Interceptor.attach(il2cpp.add(0x2512cbc), {
    OnEnter() {
      this.instance = args[0];
      money = this.instance;
      console.log("GetCoin was called, value = ", money);
    },
  });
}

function hookAddMoney() {
  Interceptor.attach(il2cpp.add(0x2519280), {
    OnEnter() {
      this.instance = args[0];
      money = this.instance;
      console.log("GetCoin was called, value = ", money);
    },
  });
}
