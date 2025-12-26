# OpenWebRX+ Kurulumu ve "İstediğin Frekansa Gitme" Özelliği

Bu proje, Debian sunucunuzda Docker kullanarak OpenWebRX+ uygulamasını çalıştırmanızı ve standart OpenWebRX'te olmayan "istediğin frekansa gitme" (Direct Frequency Entry / Center Frequency Change) özelliğini aktif etmenizi sağlar.

## Kurulum Adımları

### 1. Dosyaların Hazırlanması

Aşağıdaki `docker-compose.yml` dosyası oluşturulmuştur. Bu dosya uygulamayı Docker üzerinde çalıştırmak için gereklidir.

```yaml
services:
  owrx:
    image: 'slechev/openwebrxplus-softmbe:latest'
    container_name: owrx-plus
    restart: unless-stopped
    ports:
      - '8073:8073'
    environment:
      TZ: Europe/Istanbul
      OPENWEBRX_ADMIN_USER: admin
      OPENWEBRX_ADMIN_PASSWORD: password
    # USB cihazlarına erişim için gereklidir (RTL-SDR vb.)
    devices:
      - /dev/bus/usb:/dev/bus/usb
    volumes:
      - ./etc:/etc/openwebrx
      - ./var:/var/lib/openwebrx
      - ./plugins:/usr/lib/python3/dist-packages/htdocs/plugins
    tmpfs:
      - /tmp:mode=1777
```

### 2. Konteynerin Başlatılması

Terminalde şu komutu çalıştırarak uygulamayı başlatın:

```bash
docker compose up -d
```

### 3. "İstediğin Frekansa Gitme" Özelliğinin Aktif Edilmesi

OpenWebRX+ varsayılan olarak kullanıcıların sadece tanımlı profiller arasında gezinmesine izin verir. İstediğiniz frekansa gidebilmek için şu ayarı yapmalısınız:

1.  Tarayıcınızdan `http://SUNUCU_IP_ADRESINIZ:8073` adresine gidin.
2.  Sağ üstteki **Settings** (Ayarlar) butonuna tıklayın.
3.  Kullanıcı adı: `admin`, Şifre: `password` (veya `docker-compose.yml` içinde belirlediğiniz şifre) ile giriş yapın.
4.  **General Settings** > **Receiver Limits** bölümüne gidin.
5.  **"Allow users to change center frequency"** (Kullanıcıların merkez frekansını değiştirmesine izin ver) kutucuğunu işaretleyin.
6.  **Apply and Save** butonuna tıklayın.

Artık ana ekrandaki frekans çubuğunun yanındaki yuvarlak oklara **sağ tıklayarak** veya basılı tutarak profil dışına çıkabilir ve frekansı kaydırabilirsiniz.

### 4. Frekansı Yazarak Gitme (Plugin Kurulumu)

Eğer frekansı elle yazarak (örn: "145.500" yazıp gitmek) istiyorsanız, bir eklenti (plugin) kurmanız gerekir. `frequency_far_jump` eklentisi bu işi görür.

1.  `plugins` klasörü içinde `receiver` adında bir klasör oluşturun (eğer yoksa).
2.  Bu klasör içine `init.js` adında bir dosya oluşturun ve içine şu kodları yapıştırın:

```javascript
// init.js
Plugins.load('https://0xaf.github.io/openwebrxplus-plugins/receiver/utils/utils.js').then(async function () {
  Plugins.load('https://0xaf.github.io/openwebrxplus-plugins/receiver/frequency_far_jump/frequency_far_jump.js');
});
```

3.  Konteyneri yeniden başlatın: `docker compose restart`.

Bu işlemden sonra frekans kutusuna istediğiniz frekansı yazıp Enter'a bastığınızda, cihaz o frekansa atlayacaktır (sadece "Allow users to change center frequency" ayarı aktifse çalışır).
