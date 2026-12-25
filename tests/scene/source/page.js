// The side of the page for the test in a browser. With `#test` in the address, the program takes
// a photo, and sends it to the server that the page is from.
export default (web) => ({
  wantsPhoto: () => location.hash === "#test",
  sendPhoto(bytes, length) {
    web.stayAlive();
    fetch("/photo", { method: "POST", body: web.bytes(bytes, length).slice() });
  },
});
