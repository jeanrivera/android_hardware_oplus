/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * AIDL Codec2 component store for the Dolby (DAX3) codec stack.
 *
 * The upstream `dolbycodec2` wrapper registers a HIDL 1.0 IComponentStore,
 * which Android 17's AIDL codec2 client cannot discover. This registers the
 * same proprietary store as an AIDL IComponentStore instance named "dolby",
 * so MediaCodecList picks up the c2.dolby.* codecs declared in
 * media_codecs_dolby_audio.xml.
 */

#include <android-base/logging.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>

#include <dlfcn.h>

// C2ComponentStore is declared in C2Component.h, pulled in by the AIDL utils header.
#include <aidl/android/hardware/media/c2/IComponentStore.h>
#include <codec2/aidl/ComponentStore.h>

using aidl::android::hardware::media::c2::IComponentStore;
using aidl::android::hardware::media::c2::utils::ComponentStore;

int main() {
    ABinderProcess_setThreadPoolMaxThreadCount(4);

    // Keep the proprietary store loaded for the lifetime of the service.
    // OOS 17 ships Dolby's store as libcodec2_store_dolby_sp.so (the older
    // c2.dolby.store.so is gone). It exports the same
    // android::GetCodec2DolbyComponentStore() factory.
    void* library = dlopen("libcodec2_store_dolby_sp.so", RTLD_NOW | RTLD_LOCAL);
    if (library == nullptr) {
        LOG(FATAL) << "Cannot load Dolby component store: " << dlerror();
    }

    using GetStore = std::shared_ptr<C2ComponentStore> (*)();
    auto getStore = reinterpret_cast<GetStore>(
            dlsym(library, "_ZN7android28GetCodec2DolbyComponentStoreEv"));
    if (getStore == nullptr) {
        LOG(FATAL) << "Cannot find Dolby component store factory: " << dlerror();
    }

    auto implementation = getStore();
    if (implementation == nullptr) {
        LOG(FATAL) << "Dolby component store factory returned null";
    }

    auto store = ::ndk::SharedRefBase::make<ComponentStore>(implementation);
    if (store->status() != C2_OK) {
        LOG(FATAL) << "Cannot construct Dolby component store: " << store->status();
    }

    const std::string instance =
            std::string(IComponentStore::descriptor) + "/dolby";
    binder_exception_t ex = AServiceManager_addService(
            store->asBinder().get(), instance.c_str());
    if (ex != EX_NONE) {
        LOG(FATAL) << "Cannot register Dolby Codec2 service " << instance
                   << ": " << ex;
    }

    LOG(INFO) << "Dolby Codec2 component store registered as " << instance;
    ABinderProcess_joinThreadPool();
    return 0;
}
