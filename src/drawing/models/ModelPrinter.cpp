//
// Created by uni on 11/29/26.
//

#include "ModelPrinter.h"
#include <chrono>
#include <glm/gtx/string_cast.hpp>

void benchmark(const std::string &title, const std::function<void()> &f) {
    const auto start =
            std::chrono::high_resolution_clock::now();

    f();

    const auto stop =
            std::chrono::high_resolution_clock::now();

    const auto duration =
            std::chrono::duration_cast<std::chrono::microseconds>(
                stop - start);

    // std::cout << title << " "
    //         << duration.count()
    //         << " microseconds" << std::endl;
}

ModelPrinter::ModelPrinter(const int frame_width, const int frame_height) : current_pkmn(0) {
    opengl_conversion = FeatureMatching::compute_opengl_projection(frame_width, frame_height);

    pkmns.reserve(11);

    init_pkmn(
        "images/targets/pkmn/Glumanda_(ME_Black_Star_Promos_038).png",
        "models/3d/3DS - Pokemon X _ Y - Pokemon (1st Generation) - #0004 Charmander/Pokemon XY/Charmander/Charmander_ColladaMax.DAE");

    init_pkmn(
        "images/targets/pkmn/Glurak-ex_(Deluxepack-ex_361).png",
        "models/3d/3DS - Pokemon X _ Y - Pokemon (1st Generation) - #0006 Charizard/Pokemon XY/Charizard/Charizard_ColladaMax.DAE");

    init_pkmn("images/targets/pkmn/Dragoran-ex_(Evoli-Hain_082).png",
              "models/3d/3DS - Pokemon X _ Y - Pokemon (1st Generation) - #0149 Dragonite/Pokemon XY/Dragonite/Dragonite_OpenCollada.DAE");

    init_pkmn(
        "images/targets/pkmn/Mewtu_&_Mew-GX_(Bund_der_Gleichgesinnten_71).png",
        "models/3d/3DS - Pokemon X _ Y - Pokemon (1st Generation) - #0150 Mewtwo/Pokemon XY/Mewtwo/Mewtwo_ColladaMax.DAE");

    init_pkmn(
        "images/targets/pkmn/Pikachu_(PROMO-B_001).png",
        "models/3d/3DS - Pokemon X _ Y - Pokemon (1st Generation) - #0025 Pikachu/Pokemon XY/Pikachu/PikachuF_ColladaMax.DAE");

    init_pkmn(
        "images/targets/pkmn/Arceus-V_(SWSH_Black_Star_Promos_SWSH306).png",
        "models/3d/3DS - Pokemon X _ Y - Pokemon (4th Generation) - #0493 Arceus/Pokemon XY/Arceus/Arceus_ColladaMax.DAE");

    init_pkmn(
        "images/targets/pkmn/Despotar_(Entwicklungen_in_Paldea_222).png",
        "models/3d/3DS - Pokemon X _ Y - Pokemon (2nd Generation) - #0248 Tyranitar/Pokemon XY/Tyranitar/Tyranitar_ColladaMax.DAE");

    init_pkmn(
        "images/targets/pkmn/Karpador_&_Wailord-GX_(SM_Black_Star_Promos_SM166).png",
        "models/3d/3DS - Pokemon X _ Y - Pokemon (3rd Generation) - #0321 Wailord/Pokemon XY/Wailord/Wailord_ColladaMax.DAE");

    init_pkmn(
        "images/targets/pkmn/Knakrack_C_(DP_Black_Star_Promos_DP46).jpg",
        "models/3d/3DS - Pokemon X _ Y - Pokemon (4th Generation) - #0445 Garchomp/Pokemon XY/Garchomp/GarchompF_OpenCollada.DAE");

    init_pkmn(
        "images/targets/pkmn/Lugia-ex_(Weisheit_von_Meer_und_Himmel_211)_Veraltet.png",
        "models/3d/3DS - Pokemon X _ Y - Pokemon (2nd Generation) - #0249 Lugia/Pokemon XY/Lugia/Lugia_ColladaMax.DAE");

    init_pkmn(
        "images/targets/default.png",
        "models/3d/3DS - Pokemon X _ Y - Pokemon (2nd Generation) - #0248 Tyranitar/Pokemon XY/Tyranitar/Tyranitar_ColladaMax.DAE");
    }

void ModelPrinter::init_pkmn(const std::string &target_path, const std::string &model_path) {
    FeatureMatching::FeatureRepresentation rep;
    FeatureMatching::compute_features(features_config, target_path, rep);

    Pkmn p{
        Model(model_path),
        rep,
    };

    pkmns.push_back(std::move(p));
}

int ModelPrinter::select_pkmn(FeatureMatching::FeatureRepresentation &input_features) {
    int hit_index = -1;
    int status = FeatureMatching::compute_robust_matches(features_config, pkmns[current_pkmn].features, input_features,
                                                         50,
                                                         matching_ctx);
    if (status == 0) {
        hit_index = current_pkmn;
    } else {
        for (int i = 0; i < pkmns.size(); i++) {
            if (i == current_pkmn) continue;

            status = FeatureMatching::compute_robust_matches(features_config, pkmns[i].features,
                                                             input_features, 50,
                                                             matching_ctx);

            if (status == 0) {
                hit_index = i;
                break;
            }
        }
    }

    return hit_index;
}


int ModelPrinter::draw(const cv::Mat &input_frame, const int periodic_counter) {
    //std::cout << "===============================================================" << std::endl;
    FeatureMatching::FeatureRepresentation input_features;

    FeatureMatching::compute_features(
        features_config, input_frame, input_features);


    if (periodic_counter % 1 == 0) {
        benchmark("total", [&]() {
            current_pkmn = select_pkmn(input_features);
        });
    }

    if (current_pkmn < 0) {
        return -1;
    }


    int status = FeatureMatching::compute_robust_matches(features_config, pkmns[current_pkmn].features, input_features,
                                                         200,
                                                         matching_ctx);

    if (status != 0) {
        return -1;
    }

    inlier_target_obj_pts.clear();
    inlier_input_pts.clear();
    for (const int idx: matching_ctx.inliers) {
        inlier_target_obj_pts.push_back(matching_ctx.target_obj_pts[idx]);
        inlier_input_pts.push_back(matching_ctx.input_pts[idx]);
    }


    // todo creating this once as an attribute should be more efficient, but no idea how to do this with deleted constructors
    // but maybe you just have to write your own constructors?
    FeatureMatching::PoseEstimationContext pose_ctx{
        R, matching_ctx.rvec, matching_ctx.tvec, inlier_target_obj_pts, inlier_input_pts,
    };

    glm::mat4 pose;
    status = FeatureMatching::compute_pose(pose_ctx, pose);

    if (status != 0) {
        return status;
    }

    glm::mat4 mvp = opengl_conversion * pose;

    glEnable(GL_DEPTH_TEST);
    pkmns[current_pkmn].model.draw(mvp);

    return 0;
}
