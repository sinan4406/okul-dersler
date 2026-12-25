/* Test sayfalarındaki "Cevabı burada ara" bağlantılarının kök yolu. Yollar yalnız bu dosyadan değiştirilir.
   KOK: bu klasörden ünite klasörlerinin (U2-..., U3-...) bulunduğu klasöre giden yol, sonda / ile.
   Site ayarı, testler bilisim-teknolojilerinin-temelleri/<klasör>/U2-U3-Sinav-Hazirlik/ altına konur varsayımıyla yazıldı. */
(function () {
  var yerel = location.protocol === "file:";            // bilgisayarda mı, sitede mi?
  window.BTT_SUNUM_KOK = yerel ? "../../Sunum/" : "../../unite-sunumlari/";
  // Sitede adı farklı olan klasörler: {"bilgisayardaki ad": "sitedeki ad"}
  window.BTT_KLASOR_ADI = yerel ? {} : { "U2-Yapay-Zek-Teknolojileri": "U2-Yapay-Zeka-Teknolojileri" };
})();
