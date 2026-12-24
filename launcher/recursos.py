"""Instala la copia local suministrada junto al asistente. Sin red."""
from pathlib import Path
import hashlib,sys,os,zipfile,tempfile,json
root=Path(__file__).resolve().parent
def install(src):
    folder=root/'FC2'
    rel='games/mortal_kombat/UMK3-USA-Original.bin'
    arc='Fightcade/emulator/fbneo/roms/megadrive/umk3u.zip'
    expected=json.loads((folder/'MANIFEST.json').read_bytes())
    data=src.read_bytes()
    if len(data)!=4194304 or hashlib.sha256(data).hexdigest()!=expected[rel]:raise ValueError('ROM incorrecta')
    with tempfile.TemporaryDirectory(dir=root) as d:
        rom=Path(d)/'game.bin'
        rom.write_bytes(data)
        archive=Path(d)/'umk3u.zip'
        with zipfile.ZipFile(archive,'w') as z:
            entry=zipfile.ZipInfo('ultimate mortal kombat 3 (usa).bin',(2000,1,1,0,0,0))
            entry.create_system=0
            z.writestr(entry,data,compress_type=zipfile.ZIP_STORED)
        if hashlib.sha256(archive.read_bytes()).hexdigest()!=expected[arc]:raise ValueError('ZIP local incorrecto')
        for path,t in ((rom,folder/rel),(archive,folder/arc)):
            t.parent.mkdir(exist_ok=True,parents=True)
            if t.exists() and t.read_bytes()==path.read_bytes():continue
            if t.exists() and t==folder/rel:raise ValueError('Archivo local modificado')
            os.replace(path,t)

def retire_legacy():
    """Retire only exact, known binaries and generated copies from this installation."""
    import re, stat
    def ordinary(path, directory):
        try:
            info=path.lstat()
        except FileNotFoundError:
            return False
        if getattr(info,'st_file_attributes',0) & stat.FILE_ATTRIBUTE_REPARSE_POINT:
            return False
        return (stat.S_ISDIR if directory else stat.S_ISREG)(info.st_mode)
    def safe_dir(folder):
        if not folder.is_relative_to(root):
            return False
        c=root
        for part in folder.relative_to(root).parts:
            if part in ('..','.'):
                return False
            c=c/part
            if not ordinary(c,True):
                return False
        return True
    def obsolete(path,expected):
        if not safe_dir(path.parent) or not ordinary(path,False):
            return
        if hashlib.sha256(path.read_bytes()).hexdigest()==expected:
            path.unlink()
    legacy={
        "FC2/assets/compat/fc2-genzero-route.js": "696eca9aeb5a366473b0668abf0f4983ed55725a8d2c939989f38faefddb96ad",
        "FC2/assets/compat/fc2-main.js": "ab5ff9289b08916196b180e81665c16e5d395fbea5876db96464c8ac1bd5482e",
        "FC2/assets/compat/fc2-nativefier.json": "619a91736fcac53b0fe3d3eb62622b83fc94e1cad3a426b4170909024f16b2b7",
        "FC2/assets/compat/fcade-private.exe": "83cd1639904e75fc3e9fc869e89481b352c80d1cfc85ea542e453bdc3c8ea219",
        "FC2/assets/compat/fcade-route.exe": "fcc656b83c889ac20c550d7b98bf2c658a8b019f8ca767a7040d4cf2bd9bd1fe",
        "FC2/assets/emulator/Gens15MHZero.exe": "1fabd13fd01af572fd9b24d9c49d6fe5692bbeb3124e855b3f8c061a94560232",
        "FC2/assets/emulator/kailleraclient.dll": "3475316c1f1207d8e857497bf39c0af5a6e224a5cd45e36ad9f73b8eccefa567",
        "FC2/assets/emulator/language.dat": "de0a0e1544557179ad70077c8dc19d79a8ef4af93e14d63df03b59d6a01ed20b",
        "FC2/assets/emulator/wnaspi32.dll": "47f0c784bf18a9c2290e11ec35682ab86a6c702000c79a4a0193320a758a8ea8",
        "FC2/assets/Gens.cfg": "7b2a224ad3f025401956baadd901a994a838e654bac0ffebe52a5cd9d81fef35",
        "FC2/assets/umk3.ico": "cb8066cb33a0f61d49844ea97dfa475be5b4beb66ff4cc5248de18a0ea417c41",
        "FC2/assets/umk3_classic.png": "07569e7c1e73d2ebcabfa3eda1949775c1ebd6d3c9de4a755be1f18e11248659",
        "FC2/assets/uninstall.ico": "d332536db523b4f9a398dd1171c7bf70802830bc4f300bf097428d72926cc003",
        "FC2/automatic_lobby.py": "a82e4e4772993cc5f6f92ed3b8fa2c87f520caafd8e86edabb23e3c47d2399bb",
        "FC2/background_replay.py": "b5d73657121b183e2c4e538b25646f33f4760042700df4212f3901950c9096f0",
        "FC2/catalog.py": "0d1422c48dad916d198386c61d70c83e3e08d48f8a42f07c1bcd71ecfc06ba2c",
        "FC2/checkpoint_transfer.py": "6476b8be291a4e182aaaaf58b829f5b0c34c7a7135581f8db188977e0a553ea5",
        "FC2/continuity.py": "5a5e36d13d331e78978bd6bd67c80f9a3359467eda0308ebf87a2bd508571bae",
        "FC2/continuity_ui.py": "8e6f9fe7016e1a4380f321130e50d2b30458b652209df1a8a4a7b450c671f4d4",
        "FC2/CONTRATOS_PORT.md": "e4e37038ecff158d5163ee6f5d6cb698cb484a88bd7b88a6c4e03cd7edf44d68",
        "FC2/controller_capture.py": "570250585cd95cda223706db8435a1017043d5381fa69969bf0b1e3b1350e2f4",
        "FC2/controls.lua": "e1b2a6734da605909fd998119b46bbe2ca616fbb26b7a60531909c0372b64daf",
        "FC2/controls.py": "c775a3225b741b6862d17c919f7e7ffb242829c051797b4703295d90e267c0e6",
        "FC2/default_network.py": "245214a426fa24b01e3fc57ecd1a093c923c872a9e6e9ae44517cc477cb7e7ad",
        "FC2/desktop_shell.py": "93b8f6490816ac3cc09981d39c363accb78c51a0e68de55c747d5589350f09bd",
        "FC2/fc2_bridge.dll": "bf92af50f9a75e09bd0ae2c90fe87768896a96bb840e6a6b05a3586601736709",
        "FC2/fc2_integrity.py": "449478d0ea3deab8a683b04f8f8ba41da7a609e307d69e43ed341cf51784c204",
        "FC2/fc2_stream42.dll": "c65b0ad09eb589821f89bdc0b0fedf9feff6d2d4258339464c80bd923890b2d0",
        "FC2/fc2_stream42.lua": "f6faa3e754891c958a81f5789871da4b7a46de5d93d0635bb4019b83cc8a21de",
        "FC2/fc2_stream_dispatch42.py": "9d532a11ee92c815fdd1183af0e4c3e92971691b1837ab8d03fc353331500c16",
        "FC2/fc2_stream_session.py": "91e58bca610094e500fd6840dd7b74b1af90fc983b3c5e21f48a0755b4445b3d",
        "FC2/Fightcade/fc2-electron/resources/app/lib/genzero-route.js": "696eca9aeb5a366473b0668abf0f4983ed55725a8d2c939989f38faefddb96ad",
        "FC2/fightcade_session.lua": "530621e710c01f91aafbeadce26a5fd50f4ee980dce706226d90261ef3e39e04",
        "FC2/fightcade_ui.py": "66b09086cb6dde69cdb8d44641bd6de12bcde05558b8a6cee91514f64d8caa64",
        "FC2/genzero_controls_v10.dll": "ef40b85362b1fc85198c7b9019015e969bbe8906d8457127e68898933e2e78f8",
        "FC2/genzero_ggpo_v08.dll": "e60a3261c84688204a331242c05cee19c70e55e7d7d6c23fa8fb30f220e5fb98",
        "FC2/genzero_observer44.dll": "e9f8ad3e4120fe7dfaa714ec588f19a8a4efb8eda6088e89398ee0e64efdfdf9",
        "FC2/genzero_video_v01.dll": "3eca43d5d0c4721ab77a80f992d049827d3fb8a90297df977ecbe6950ae915ee",
        "FC2/gui.py": "c57ae343151f5a570c5f23145e5d1f4bd715f86b8f382ee46c6434dd09510077",
        "FC2/history_analysis.py": "60d828d0d65f9a07c00d97894130fbb1bae12fe33ee3b2e9b265f4b67cd5a5b6",
        "FC2/hole_punch.py": "62c65bab8260aa459ad49b13ae86b57bd31be4654f9d1e2db6dda4897282a0db",
        "FC2/inline_workspace.py": "ebeadc607ce941277a87e506849e782429bd96d4d62001177051bd50933f3782",
        "FC2/input_probe.py": "3d90daed1925a1cb59d87ea65c4c4f8ffefdc62289a8610f6b7148158fdfb439",
        "FC2/install_policy45.py": "70aac960711000db278e2b845e55e05aeb84fd0164f02ea496158d7459774bfc",
        "FC2/install_setup.py": "5b2f7958315bcd3f8e2760534315f4edba3db54106cd9b020a5979e77bc120f0",
        "FC2/invitations.py": "9dc780e7334874597d0e35b2a3806a3a7d71e4f83cc8663aafcba43583955966",
        "FC2/kaillera_bridge.py": "ae8e68ceca2df20918bb785c95682d0277a5ae09a66edf236a638fdf4114a733",
        "FC2/kaillera_directory.py": "c343c2f0d2e0fa9c94bcc8cb8056fdac81c856565df8da71d46c8b766bedd5dc",
        "FC2/kaillera_embed.py": "97078cfd636dce2679b946489f8a4a39311a45e9a871342b84bfce1394883b55",
        "FC2/kaillera_list_v02.dll": "43bc8d26205703ae890f0a0f5cc34f80aeffd0f479323c58a2df2129c1710dd3",
        "FC2/kaillera_native.py": "89aae720bae9a2ca4128c6ad78878fc1de08edd8c4205fb6a0c9b6b098ea43fd",
        "FC2/kaillera_offer.py": "2a3eee29d26e83ef71ec0a69c45ea600bb207af9baadea238291a35c3e389fa8",
        "FC2/kaillera_room_ui.py": "5bc3eb950b9e2d2a13664aadac9dd80a8a0620b585a3a04c09044f8985f125e5",
        "FC2/kaillera_room_wire.py": "26e670e7e74afc223cb1b212947ec54cd5871197574e2fe10485e0af4beb3d17",
        "FC2/kaillera_server_context.py": "06c344189c7ef600b99f23274bae8ee9b4a4dfc1ce639ae6f41670d52ab356fb",
        "FC2/kaillera_transport.py": "bcb8f7440d894f258cadeaec250cb5b7f7ccf7237431b151f6ee21cadfca0c0e",
        "FC2/kaillera_tv_manager.py": "fdc9e1bcd679af54860068df4ad363e7c6031c4def17b308c259db21a7c3c687",
        "FC2/kaillera_tv_ui.py": "d16018a0d3462b03bfd0c49473de1a14cd8c5af0471b860f6687c65340d320da",
        "FC2/kaillera_watch_stream.py": "6540759655056c48d34f867830c2c2d2871dcd33be46f86818fb9ff1e63da75a",
        "FC2/kaillera_watch_wire.py": "73ded709cabbac2a20e5bae30faf7a3bb4f4780762a3c8d48fab9d0c7c95dc13",
        "FC2/kaillera_window.py": "085ee0ed80c2e0380ed1179a5deca4ca2dc2f0f946cd8c36498840cd0f3567fc",
        "FC2/launcher.py": "8a0d3b39c184b58e84b1585f0fa66c9eecad63b9fdbb69a33c4993543339a8cb",
        "FC2/LEEME.txt": "28243cff83001fc2a3c93f7c125c245e2afceac66bf9fc5e11145e486295506a",
        "FC2/LEEME_KAILLERA38.txt": "286ed42edde26d794f5d03c2f6e816b1223b9deb611f3b60431784be59971111",
        "FC2/live_score.py": "a02669d5db96b8350f4b37ac314b7ff78c5fcef3f700d5a83dd6a876342a30a6",
        "FC2/lobby.py": "34552d4c45ded2225c390116497abf81ac399160a513dab52ae4cf502789c886",
        "FC2/local_mk.lua": "2b244f8389df4e7b2051fcc129bb8d2d3bcbb175ed779e457331de534db9ff57",
        "FC2/local_play.py": "cdcc0978b800c86ee1db33f29cc37b4a7745a107dc6265e521db07f0f8ea040c",
        "FC2/match_settings.py": "f9ad7d73ddb97e8cc64c57bc98a98427b5d71bf4caa5334c6281d367ac4f3e8c",
        "FC2/match_summary.py": "3ba83417594f75c2947660d9fd8d63278e86eb772d87f4bbebaf9bd111b1086e",
        "FC2/media_library.py": "aea62353a5c9d7d553882aa1bb204193c02358f02a39f1c78f45228647d2e17d",
        "FC2/my_ip.py": "5846dd216689087e510dc2fc255add2bd7a6a291c493622e3e84ffb7caf4dae8",
        "FC2/nat_observers.py": "c9d1793318e215f111f3a68c09778706a00d1ea52c3d3d7f7a6d42814d529bc0",
        "FC2/nat_signal.py": "a5d3def9c5b7bf3d61b616ca72ad9ac9a95d600b009402682fc30dc2a13b14ca",
        "FC2/native_relay38.py": "06f9c160ae43629037e66b1662ed7dc835bf83db5f20ebe0b53759d6d8a9bece",
        "FC2/network_diagnostics.py": "ba6f5ec68fb000b31fb354cf5757e32e41ba4535f9c0f43ac4af049cf71a450c",
        "FC2/network_migration.py": "24e4629d45934003ca827c7a76e7c5d0921fa466b140b7b3aff7b29a61449622",
        "FC2/network_session.py": "e49753857a2f54f2fb77a806b02c047afad6183be6eff1547e44d63172ffd824",
        "FC2/network_store.py": "36f0248cf985e659145cb01e674b6018bd6a54db436e2d14c996d0ec7e712205",
        "FC2/network_wizard.py": "7538bfee5d5099b3799aec0e2d89b02f4b3119291d4956e9fb41f5a89098237a",
        "FC2/NOVEDADES41.txt": "be5f285da65d55468639d8ba26f4b1dc9b691cb34f5bd6049c2ca94060339eec",
        "FC2/NOVEDADES42.txt": "c8273b587f4d424dee0603a78ee56b5db3d3f9150eeb4f09bd8275c49a6f69db",
        "FC2/NOVEDADES43.txt": "cb19b6ead6e836fa53c8e1ce97cedde8e16e220f02bfe3640186ed01296b82b6",
        "FC2/NOVEDADES44.txt": "32f3d0b3b3313f2148b990d5dbb1a330ef151a98e693cf846149457006b7d59a",
        "FC2/NOVEDADES45.txt": "32a7a6d238470b028feff839efebb8e19fd3eba48b72831ad03f6043ff1ee34e",
        "FC2/NOVEDADES46.txt": "bb5f3c317f186992603f932feeb275e322d31a14c67b56eab5bba5e43e78de1b",
        "FC2/NOVEDADES47.txt": "8b7e650cbbea6112ce4962d3cbe0b1f075915b082944a231cb3dcfd571ae4052",
        "FC2/NOVEDADES48.txt": "8b24315ae0e2422278ad4ce8ebcc242610c9468157de20555930d95de1db435f",
        "FC2/NOVEDADES49.txt": "315d706eecc29700ef97fe4beeefb24164608bf1044cc27fd4624711dfa23f51",
        "FC2/NOVEDADES50.txt": "d9217bb22973f4b961f3e699d5275b71b03505b332783521f8021ae99f25faaa",
        "FC2/NOVEDADES51.txt": "92d6f143eade0bc45b808820635f27b72fce510841df2be26cdf701decbafe32",
        "FC2/NOVEDADES52.txt": "8800245cf468da12072e644ce8114762753b98feac378cb6014876b09a0d6f2f",
        "FC2/NOVEDADES53.txt": "c4493f8995b943fdb07f9ccab91a9201d8ab37fbe758a169e2ba519182a7cb92",
        "FC2/NOVEDADES54.txt": "ed0b4cfc13c9ea713d535979681c7240d6ed40a08a3622d76e28bee41780008a",
        "FC2/NOVEDADES55.txt": "9ee487c2b99e7a09a9f6b6302c317f346882b81f2417ebe8d5ef3d600f65179e",
        "FC2/NOVEDADES56.txt": "2cec91882751fa1e189081518a07a8b77dea9c7e92c220bad81e64d65649b8df",
        "FC2/NOVEDADES57.txt": "b2b3f934cf0981f5772dc877533632a41d1d69e9915a92f6de6b1d1ed478efe5",
        "FC2/NOVEDADES60.txt": "dbbe9edb7343f3e2d656e4ef2a6d70988643813fb5fb7a1dea3242ffe0bf7bae",
        "FC2/NOVEDADES61.txt": "d4defd6894aea144f21a771ab238e3f0a8810b88d02fb2ec0e3499c448dd8241",
        "FC2/NOVEDADES62.txt": "469349c9a29280f5c65b10237bbf2749726c99b9b90727a2aa752135972fc311",
        "FC2/NOVEDADES63.txt": "46dde1c0d23ac4b711a2b27bea709eda067b9b71fa4f942d9ee1e8868cf3ee34",
        "FC2/NOVEDADES64.txt": "a061aa2d31ab8b05678713d57bf7d6e71648068d914e83fd64da76284977948b",
        "FC2/NOVEDADES65.txt": "93891925d0193070647d8e63cb84f761e729f73a8e34daccfc581c21c5a01c50",
        "FC2/NOVEDADES66.txt": "242450bd0625570423875f169a171223b8a57b1c4a4fb8dbbdde2b79ee585ad7",
        "FC2/NOVEDADES67.txt": "b54c6b0c8c6ecd9d91cd2d8aa7d9fc44cff2e9f4c81b61c444ebe62281a86e17",
        "FC2/observer_bookmarks.py": "7a136403b309e3cf8e2d4041e6f1bf8a5fece0ca57252cda53d573f078031b88",
        "FC2/observer_processes.py": "7c6727464bfd79f8196cd6e205a364756b8898c078820d5d646b0dc3c0fb6817",
        "FC2/online_lobby.py": "1e92bbad2050b675a9d27d21b352eda633fba076ba5b14d368eeecfc6acdd1a3",
        "FC2/online_server.py": "e562b376a74380b3008c4d9974a9be2ecdebbd177b7c526976b904e80f5d7c1c",
        "FC2/online_tunnel.py": "6c4bedf39fa62c00dbb17c3d5ced6ec08a0f8db4b71dd8d4035243ccfdbc0bca",
        "FC2/online_wire.py": "7d420b5cdb212e3c15d3c2ca92deb7d76c43ce183c874d36b0229e0aa2fcd767",
        "FC2/participant.py": "2f49047254859c7134b300bf9f7ce839a1a765f099dd3509d252143d76384528",
        "FC2/playback.lua": "e9628d9a26617aecab9d22b7b94016ab1a4cf023c6b9222f71ed92a4a62f0008",
        "FC2/player_sessions.py": "07d08e6c69df6bd348b4f4297a7191f5804bff71b872a26a688ce7165cc5418a",
        "FC2/profile_migration.py": "f69a4809df788cbd4a229430e7fd89c3609b3ce4d6863487edbe4bc6814ddc81",
        "FC2/profile_ui.py": "12113537a073ae47838aec72f85172d45a6d2dedac047f5a2340315d3c38f59a",
        "FC2/radmin_backend/bootstrap_public_key.json": "348aa2ec64bd35bdda98aaadb1b11f57b566dc916d46f6128b5dfbcbf0e37150",
        "FC2/radmin_backend/control_session.py": "32fc61ad0429cd0196b677130dd57de3fb2a76610e0c38840a03ce6bae94bc4c",
        "FC2/radmin_backend/direct_route.py": "d77a10ea42becc0d11a3a6c5a0be7727021964a6d2eef43fc0807e694bde5888",
        "FC2/radmin_backend/follow_bootstrap.py": "abd5f18cd445cc631acca0dab6b811826a56ad8877c1c80aff3088c93f2f1854",
        "FC2/radmin_backend/messages.py": "56260341954fccea7558408bdf24ae7cf0ae0eebf59c643df92ae2731b260113",
        "FC2/radmin_backend/peer.py": "0a5418517730168133800fba5c18ca8f8bcd9062634f10ede7cd29cafc5b7de1",
        "FC2/radmin_backend/portable_session.py": "be737bdb8cb9bfe8cd17025e0d0bd80032c6dd0aaf20670015c75c2c17bc1c6e",
        "FC2/radmin_backend/protect_profile.py": "be376f5917aefff7a2899b408b464ae36ae4e05315dcf0fdefd1ca6a299715b5",
        "FC2/radmin_backend/python32/_asyncio.pyd": "ac237b231d4ef7faea43867c7cd55415349a22364cd4cd6302733953b69942de",
        "FC2/radmin_backend/python32/_bz2.pyd": "1668ed01d5a98c78affae5ede595b6a8a88bcedc960b55ae0647b5019c01f644",
        "FC2/radmin_backend/python32/_ctypes.pyd": "bab71ca9e43ce40a1153c892505b5586d27fb242ff0ee53c86bc56bb987c8528",
        "FC2/radmin_backend/python32/_decimal.pyd": "4e2ef0a7d660451e16667dd9763e860b2ccf3e14027faf96a366560550784b36",
        "FC2/radmin_backend/python32/_elementtree.pyd": "27654fd23414e4b02ed2f704be6d766a620df0c46d24e1472d42d4a5a94ac18e",
        "FC2/radmin_backend/python32/_hashlib.pyd": "4eb5aeb29773bd64a26d67a70b786f849de4c2f3c6c9f203293275d12718a295",
        "FC2/radmin_backend/python32/_lzma.pyd": "c7adc87bea40c23fe6fbc16a897e988399a4cc393a6b2576780132d2849a05b0",
        "FC2/radmin_backend/python32/_msi.pyd": "19c7c5431ae75c1f4cf1c160f849ddfd7d9f635334bc47d724f3c22e056b4c12",
        "FC2/radmin_backend/python32/_multiprocessing.pyd": "acf980c886a219fe80be64474dbc2128da9aee3deba9750bfa88d18c68a99ef4",
        "FC2/radmin_backend/python32/_overlapped.pyd": "ded79a43bdb5358c3a642180854bbd22156a0b906c20cadaa78115d97654620f",
        "FC2/radmin_backend/python32/_queue.pyd": "10ee690b31e30a7753669159df109d52e3150ea65d06b68e14adbfb185cb97ca",
        "FC2/radmin_backend/python32/_socket.pyd": "c2e92ea277a10e189a3efe90a805b4300b3e0b7a4fc1cde30c552f8b4254baa9",
        "FC2/radmin_backend/python32/_sqlite3.pyd": "50e8c193933628151c86fee7c73081503c92433a619c75467deba8d92cf8425f",
        "FC2/radmin_backend/python32/_ssl.pyd": "0b00b216369e380855e69c9c3c74cd932071480e4c2954ba4420ca71aafc29ca",
        "FC2/radmin_backend/python32/_uuid.pyd": "9ae94273540ea7ccf0569366d0653e25af33b391742188f1dcdfc55a9a73fce4",
        "FC2/radmin_backend/python32/_wmi.pyd": "0ec09519a9e31dc8e3087bfa9f400f20296971730558a5822dbe31cfd0bd1a60",
        "FC2/radmin_backend/python32/_zoneinfo.pyd": "2d2728e180cfacd7d0f9897ba7096740856938e43258caa683032809b92da3b0",
        "FC2/radmin_backend/python32/libcrypto-3.dll": "d86d229f944d8a12a19405b95e99a6c5a3fd5ed245ff62470ed91fa613b48add",
        "FC2/radmin_backend/python32/libffi-8.dll": "b982741576a050860c3f3608c7b269dbd35ab296429192b8afa53f1f190069c0",
        "FC2/radmin_backend/python32/libssl-3.dll": "c1e7bbda0534fb7f15e1fc98a787999d3883fb16e428d264637888cf364f2d31",
        "FC2/radmin_backend/python32/pyexpat.pyd": "49000c7caaf7bed8ae6d8b4e78d0f21bfea4e8b5b37c4d82cd81f14365bb726e",
        "FC2/radmin_backend/python32/python.cat": "03446033ba0fba6ebbf45ec03251365693da0a8b91260951e64d112eebbacf06",
        "FC2/radmin_backend/python32/python.exe": "afadcb9072665e6d780df6d8ea146e129ac785ea6429ad1dfdae2f330d69c72e",
        "FC2/radmin_backend/python32/python3.dll": "c36c64b7981595114e81c64e150ffd96670d0fa046cba8d523e7c3c2dc73bea1",
        "FC2/radmin_backend/python32/python312._pth": "2820f241bc9d6810d4db21c21cca3845799367fbdf0199620fb37c86a74b945c",
        "FC2/radmin_backend/python32/python312.dll": "b01f825acede393d33cc857f15e658e927081f8d888b7d483f5461db21830942",
        "FC2/radmin_backend/python32/python312.zip": "b53fab229d9319ce06b0fa1a17c26359014f4df11290c5d186981c8edbe87733",
        "FC2/radmin_backend/python32/pythonw.exe": "91c221e54362c846bbef1ae13de242d933de782d3ba5eb1ab773e6a5b0bc8502",
        "FC2/radmin_backend/python32/select.pyd": "bfe252c338b9cac6731d7c3acf3ee39acf296cb36696e3c0c3d0a31b729dda7d",
        "FC2/radmin_backend/python32/sqlite3.dll": "a02a999133b61d53d6ffe635340765ebc400995259ba5f7217690ca4c32bbf63",
        "FC2/radmin_backend/python32/unicodedata.pyd": "b2381a0c2710828c799865175c10ac9b989200b1df505362c3549e3b2f0f3425",
        "FC2/radmin_backend/python32/vcruntime140.dll": "bf33857f46e56ea7930c1eea25c5f7175a6aaa3df36bf8301a785e6ca726a0b9",
        "FC2/radmin_backend/python32/winsound.pyd": "559719bbffdf7e8d35744338d1c05582a56925e3d854fad481c5e61906fc9791",
        "FC2/radmin_backend/relay_socket.py": "aade71bb08888cb18c65154a98066910a7656ca7773901693baaf1acef99f633",
        "FC2/radmin_backend/rsa_handshake.py": "e7b274202bd005fc21efa1e510119e29fc49b3107066ad37624ef79625899747",
        "FC2/radmin_backend/shelper.dll": "d89daf6bcd5cafa3c7f6173f835ccf045baf8e7134f868819db6fd7615959ac4",
        "FC2/radmin_backend/worker.py": "67aef72f14dc2208fc1c125e1f16208825bcc5cd1c8e471ffcf5c2a22930d7ae",
        "FC2/radmin_integration.py": "4fa41c0f35cb9086fd69185058f370103fc6be3d67f91a6c6f3f163750d8acca",
        "FC2/radmin_lobby.py": "80fe50d2c3a5ba0ffa940f917112280d221aaa750f1839cc8492e72fc9187bc5",
        "FC2/radmin_updater.py": "2df92b021fdd956b8d1a52669cbc36a8418ee78e4e01e0b426fdfd57bcaa8579",
        "FC2/README_SERVIDOR.txt": "8b60deea09b17c203ea0e783b7a563cf6cbdc3644e295cee3af7e6d413d08519",
        "FC2/reconnect48.py": "9d4f0f24fdb8906d3be5d19c483df1cd3ffc6f6222533617a434c072796895da",
        "FC2/recordings.py": "a774f68a3a1f76fcbe16edfc9b5dd54edbb57618fe3e5e82c6ea0cd3cd719a7d",
        "FC2/relay_game.py": "82fa835952a4bad0e8f49afb0e4db342108b797e46640b5048c191a0bf386ffc",
        "FC2/relay_restore.py": "e377cacc6e3a94d06ff32e2b38b58344b37ac6b90c8baf0a19bb48a8920caad5",
        "FC2/relay_server.py": "49983a15b4c4009c203b5adc55777a588774f9eced3a062cae3fb8c3eb03c287",
        "FC2/resume_room.py": "34effd01eb35c27e3049afdc6df1a4dfdd8fd595aa66c703940c17b0ba212e86",
        "FC2/room_invites.py": "d57bf7b4f3441bd6d64b1c22828ec0d6fad248a0057afd9f863565745c1596bd",
        "FC2/run_app.py": "b1967e71430e260ee9873096496826c8193b1a1f7778ca61257bf70b8cce2390",
        "FC2/saved_networks.py": "256978409c86390a866917b3e91ad088bc007b693339225aed4c0053922b879b",
        "FC2/selected_checkpoint.py": "90b07398886de7e3f01c01ab4051e5743fba506fd0f2c107060f0c65d1da60dd",
        "FC2/session.lua": "42d46fa5923e96cd2cd8b3c83f989ee7ff8ad8ac6d8a27a4cdce72c72f4939ec",
        "FC2/single_instance48.py": "a6dffc2de1f21b704fe2659fde75c3216ccd221658a3bfae2133260511fe1424",
        "FC2/soft_hold48.lua": "8aff4e5b1f401dd18850779db930345ac6041b5c0550ae220dc75184a9ff1cdb",
        "FC2/soft_hold48.py": "9ae146609dc5e25d5563d9ca27ae5d81dded14e7f9330a508ad83c9ae893bdba",
        "FC2/spectator.lua": "e4028093f3365e6f2f90f9df7aceacef112798a51f7cf5546785d96226f9b4f4",
        "FC2/spectator_ui.py": "d5a930495bb5e69628916ee3f5b56499100ef7e9a25b58ad0b269868404e44ef",
        "FC2/spectators.py": "7bbb7c5fcd4eda30077c001451fdd3362577ef0851e93c0dc9c8eb2c8fee263d",
        "FC2/stream_windows42.py": "920dcff78a09278e74bd531ca3196fdd6ded8667da7b33e4d45d4696434fde9d",
        "FC2/tools/video/BUILD_VERSION.txt": "711056f2bc922237113d5defe7da4dbd97beaab41098e5f8d425753dbfea99ff",
        "FC2/tools/video/COPYING_GPLv3.txt": "8ceb4b9ee5adedde47b31e975c1d90c73ad27b6b165a1dcd80c7c545eb65b903",
        "FC2/tools/video/ffmpeg.exe": "3256173f3f8bffd7df12227c68adf68025edb1832273a9530688a7bb1ed8edec",
        "FC2/tools/video/ORIGEN.txt": "08655d9f683fc0330a60bb81b5863540f8951b0662e9305929a5935ae84b6761",
        "FC2/uninstall37.py": "99bbc4df1692d2f34482d7868d067d470ca822f4d85775e9cd7b1a36b17c4de2",
        "FC2/uninstall45.py": "22860130a240888768d985f689f8b2665a2e02a6b81aad4e6dc3a985390e7a9b",
        "FC2/uninstall_worker45.ps1": "722deddc17a5d100d3b30f0835363c0b25958e15dcc0e75d46364f9fda611017",
        "FC2/user_profiles.py": "30b4043694352bb13bdfda5d5331fc82635397284ed28b63eff09c933e94d5d7",
        "FC2/video_capture.py": "e49deff268e17177e5bae7b0a9d49a38f0e6601bee8f7f8935346bc709e6f072",
        "FC2/win_detector.lua": "580477510cdd8891b94695f997c885388f3ef1afd2a4a94c15a46fc478924e0a",
        "FC2/window_policy.py": "a72951af1807abf59c739ef78e22e4c89e9879e645b58f9c784b912c45833551",
        "genzero70.py": "41d472c885d99e83d3c59fbfbc8e32d22078d38f1cd4e3540abf0003489a54d8"
}
    for name,h in legacy.items():
        obsolete(root/name,h)
    # No scans of unrelated profiles, no recursive directory removals.
    old_session={
        "assets/Gens.cfg": "7b2a224ad3f025401956baadd901a994a838e654bac0ffebe52a5cd9d81fef35",
        "assets/compat/fc2-genzero-route.js": "696eca9aeb5a366473b0668abf0f4983ed55725a8d2c939989f38faefddb96ad",
        "assets/compat/fc2-main.js": "ab5ff9289b08916196b180e81665c16e5d395fbea5876db96464c8ac1bd5482e",
        "assets/compat/fc2-nativefier.json": "619a91736fcac53b0fe3d3eb62622b83fc94e1cad3a426b4170909024f16b2b7",
        "assets/compat/fcade-private.exe": "83cd1639904e75fc3e9fc869e89481b352c80d1cfc85ea542e453bdc3c8ea219",
        "assets/compat/fcade-route.exe": "fcc656b83c889ac20c550d7b98bf2c658a8b019f8ca767a7040d4cf2bd9bd1fe",
        "assets/emulator/Gens15MHZero.exe": "1fabd13fd01af572fd9b24d9c49d6fe5692bbeb3124e855b3f8c061a94560232",
        "assets/emulator/kailleraclient.dll": "3475316c1f1207d8e857497bf39c0af5a6e224a5cd45e36ad9f73b8eccefa567",
        "assets/emulator/language.dat": "de0a0e1544557179ad70077c8dc19d79a8ef4af93e14d63df03b59d6a01ed20b",
        "assets/emulator/wnaspi32.dll": "47f0c784bf18a9c2290e11ec35682ab86a6c702000c79a4a0193320a758a8ea8",
        "assets/umk3.ico": "cb8066cb33a0f61d49844ea97dfa475be5b4beb66ff4cc5248de18a0ea417c41",
        "assets/umk3_classic.png": "07569e7c1e73d2ebcabfa3eda1949775c1ebd6d3c9de4a755be1f18e11248659",
        "assets/uninstall.ico": "d332536db523b4f9a398dd1171c7bf70802830bc4f300bf097428d72926cc003",
        "controls.lua": "e1b2a6734da605909fd998119b46bbe2ca616fbb26b7a60531909c0372b64daf",
        "fc2_bridge.dll": "bf92af50f9a75e09bd0ae2c90fe87768896a96bb840e6a6b05a3586601736709",
        "fc2_detector.py": "d1869d1128b9011c892aef3b58ced173e13ee7a2c9267422bf1c69773a1a944d",
        "fc2_ggponet_loopback.dll": "0be1e5d1d3843e435c40774bd861dca2fb0ac49539bc1cff85c2498a55a70a7e",
        "fc2_ggponet_original.dll": "a7721eafb66fed1c0383b4dbc62ad61e9837acab9762586fe9fe39adbe1615a8",
        "fc2_ranked.py": "6d532e362912e763e4b5f0189342c48c25238721354086d7f1f15fc29bbf46a8",
        "fightcade_session.lua": "530621e710c01f91aafbeadce26a5fd50f4ee980dce706226d90261ef3e39e04",
        "genzero_controls_v10.dll": "ef40b85362b1fc85198c7b9019015e969bbe8906d8457127e68898933e2e78f8",
        "genzero_ggpo_v08.dll": "e60a3261c84688204a331242c05cee19c70e55e7d7d6c23fa8fb30f220e5fb98",
        "genzero_video_v01.dll": "3eca43d5d0c4721ab77a80f992d049827d3fb8a90297df977ecbe6950ae915ee",
        "local_mk.lua": "2b244f8389df4e7b2051fcc129bb8d2d3bcbb175ed779e457331de534db9ff57",
        "soft_hold48.lua": "8aff4e5b1f401dd18850779db930345ac6041b5c0550ae220dc75184a9ff1cdb",
        "soft_hold48.py": "9ae146609dc5e25d5563d9ca27ae5d81dded14e7f9330a508ad83c9ae893bdba",
        "gens/Gens15MHZero.exe": "1fabd13fd01af572fd9b24d9c49d6fe5692bbeb3124e855b3f8c061a94560232",
        "local/MortalKombat/Gens15MHZero.exe": "1fabd13fd01af572fd9b24d9c49d6fe5692bbeb3124e855b3f8c061a94560232",
        "gens/kailleraclient.dll": "3475316c1f1207d8e857497bf39c0af5a6e224a5cd45e36ad9f73b8eccefa567",
        "local/MortalKombat/kailleraclient.dll": "3475316c1f1207d8e857497bf39c0af5a6e224a5cd45e36ad9f73b8eccefa567",
        "gens/language.dat": "de0a0e1544557179ad70077c8dc19d79a8ef4af93e14d63df03b59d6a01ed20b",
        "local/MortalKombat/language.dat": "de0a0e1544557179ad70077c8dc19d79a8ef4af93e14d63df03b59d6a01ed20b",
        "gens/wnaspi32.dll": "47f0c784bf18a9c2290e11ec35682ab86a6c702000c79a4a0193320a758a8ea8",
        "local/MortalKombat/wnaspi32.dll": "47f0c784bf18a9c2290e11ec35682ab86a6c702000c79a4a0193320a758a8ea8"
}
    for parent,pattern in (('FC2/fc2_data',r'(?:game|local)_\d{8}_\d{6}_[0-9a-f]{6}'),
                           ('FC2/sessions',r'observer_fc2_\d{8}_\d{6}_[0-9a-f]{8}')):
        directory=root/parent
        if not safe_dir(directory):
            continue
        for session in directory.iterdir():
            if not re.fullmatch(pattern,session.name) or not ordinary(session,True):
                continue
            for rel,h in old_session.items():
                obsolete(session/rel,h)
            for sub in ('assets/emulator','assets/compat','assets','gens'):
                d=session/sub
                if safe_dir(d):
                    try:d.rmdir()
                    except OSError:pass
    for sub in ('FC2/assets/emulator','FC2/assets/compat','FC2/assets'):
        d=root/sub
        if safe_dir(d):
            try:d.rmdir()
            except OSError:pass
if __name__=='__main__':
    install(Path(sys.argv[1]))
    retire_legacy()

